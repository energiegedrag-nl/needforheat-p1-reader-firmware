// To create the JSON and read the P1 port
#include <algorithm>
#include <string.h>
#include <sstream>
#include <utility>
#include <vector>
#include <scheduler.hpp>
#include <p1.hpp>
#include <P1Config.h>
#include <p1base_v3.h>
#include <dsmr_timestamp.hpp>
#include <dsmr_timestampTest.hpp>

// ESP-IDF drivers:
#include <esp_timer.h>
#include <sys/time.h>
#include <generic_esp_32.hpp>
#include <scheduler.hpp>
#include <secure_upload.hpp>
#include <measurements.hpp>
#include <util/nvs.hpp>
#include <util/round_trace.hpp>
#include <util/error.hpp>
#ifdef NFH_BOARD_P1BASE_V3
#include <device_menu.hpp>
#include <esp_system.h>
#include <meter_wait.hpp>
#include <specific_m5coreink/battery_voltage.hpp>
#include <specific_m5coreink/rtc.h>
#endif

auto secureUploadQueue = SecureUpload::Queue::GetInstance();

namespace
{
	int64_t s_telegramAt_us = 0;	// esp_timer time at which the last telegram with a meter time came in; 0: none
	time_t s_telegramMeterTime = 0; // what the meter's clock said in it
	uint32_t s_skewReportedFor = 0; // the NTP sync (UTC s) the last meter_clock_skew__s was about

	/**
	 * Upload how far the meter's clock is off, once per NTP sync: on battery the CoreInk syncs about once a day, and
	 * between syncs its RTC only counts whole seconds. The sync may come after the telegram in the same round: the
	 * telegram's arrival is kept on the monotonic clock and converted with the wall clock as it is now. Positive: the
	 * meter is behind, as clock_skew__s. The meter counts whole seconds, so expect 0 to 1 s for a meter that is right.
	 */
	void ReportMeterClockSkew()
	{
		if (s_telegramAt_us == 0)
			return;
		uint32_t syncedAt = 0;
		if (NVS::Get("nfh_storage", "ntp_at", syncedAt) != ESP_OK || syncedAt == s_skewReportedFor)
			return;
		struct timeval now = {};
		gettimeofday(&now, nullptr);
		const int64_t now_us = static_cast<int64_t>(now.tv_sec) * 1000000 + now.tv_usec;
		const int64_t mono_us = esp_timer_get_time();
		if ((static_cast<int64_t>(syncedAt) + 1) * 1000000 < now_us - mono_us)
			return; // synced before this start: the clock has run on the RTC since
		const int64_t arrival_us = now_us - (mono_us - s_telegramAt_us);
		const double skew_s = (arrival_us - static_cast<int64_t>(s_telegramMeterTime) * 1000000) / 1e6;
		Measurements::Measurement::AddFormatter("meter_clock_skew__s", "%.2f");
		Measurements::Measurement skew("meter_clock_skew__s", skew_s);
		secureUploadQueue.AddMeasurement(skew);
		s_skewReportedFor = syncedAt;
		s_telegramAt_us = 0;
	}

	/**
	 * The time string as the meter sent it (Europe/Amsterdam; DSMR 4 and later end in S or W for summer or winter
	 * time), so a conversion can be checked or done again later. With the converted time, or the round's when that failed.
	 */
	void AddMeterTime(const char *property, const std::string &text, time_t converted)
	{
		if (text.empty())
			return;
		Measurements::Measurement::AddFormatter(property, "%s");
		Measurements::Measurement measurement(property, text.c_str(), converted == TIME_UNKNOWN ? 0 : converted);
		secureUploadQueue.AddMeasurement(measurement);
	}

	/** A reading that was in the telegram; not the -1 that stands for a missing one. time 0: the time of the round. */
	void AddReading(const char *property, double value, time_t time)
	{
		if (value < 0)
			return;
		Measurements::Measurement measurement(property, value, time);
		secureUploadQueue.AddMeasurement(measurement);
	}

	/**
	 * Why a meter could not be read (well), e.g. "no telegram, 812 bytes, 17 us, 115200 8N1", to find out afterwards.
	 * Nothing for a good read, a meter without gas, or no meter at all (p1_meter__V tells that).
	 */
	void AddReadDiagnosis()
	{
		const P1ReadReport &report = *p1LastReport();
		bool tell = report.problem != P1_READ_OK && report.problem != P1_ERROR_GAS_READING_NOT_FOUND;
		if (report.problem == P1_ERROR_NO_DATA)
#ifdef NFH_BOARD_P1BASE_V3
			tell = p1base_meter_power();
#else
			tell = false;
#endif
		if (!tell && !report.parityStripped)
			return;
		const char *serial = report.baudrate__b_s_1 == 9600		? "9600 7E1"
							 : report.baudrate__b_s_1 != 115200 ? "no baud rate"
							 : report.parityStripped			? "115200 7E1"
																: "115200 8N1";
		char text[80];
		snprintf(text, sizeof(text), "%s, %u bytes, %d us, %s", p1ProblemName(report.problem),
				 static_cast<unsigned>(report.receivedBytes), static_cast<int>(report.flankInterval__us), serial);
		ESP_LOGW("P1", "diagnosis: %s", text);
		Measurements::Measurement::AddFormatter("p1_diagnosis__str", "%s");
		Measurements::Measurement measurement("p1_diagnosis__str", static_cast<const char *>(text));
		secureUploadQueue.AddMeasurement(measurement);
	}
} // namespace

std::string hexToNormalString(const char *hexString)
{
	std::string normalString;

	size_t len = strlen(hexString);
	ESP_LOGD("P1", "hex-encoded string length: %d", len);
	if (len % 2 != 0)
	{
		ESP_LOGE("P1", "Invalid hex-encoded string length");
		return "";
	}

	for (size_t i = 0; i < len / 2; ++i)
	{
		int byte;
		if (std::istringstream(std::string(hexString + 2 * i, 2)) >> std::hex >> byte)
		{
			normalString += static_cast<char>(byte);
		}
		else
		{
			// Handle conversion error
			ESP_LOGE("P1", "Error converting hex to byte");
			return "";
		}
	}

	return normalString;
}

#ifdef NFH_BOARD_P1BASE_V3
namespace
{
	/** Decimal comma, as on the other NeedForHeat screens. */
	std::string Decimal(double value, int decimals)
	{
		char text[16];
		snprintf(text, sizeof(text), "%.*f", decimals, value);
		for (char *c = text; *c; c++)
			if (*c == '.')
				*c = ',';
		return text;
	}

	/** DSMR version as it is written in the standard: with a dot, e.g. "5.0". */
	std::string DsmrVersion(float version)
	{
		char text[8];
		snprintf(text, sizeof(text), "%.1f", version);
		return text;
	}

	/**
	 * Screen 8 (P1 overview) when telegrams arrive, screen 9 (P1 cable diagnosis) otherwise. Sizes follow the
	 * readable 1-bit layout of the generic e-ink GUI: a main value with its unit, at most three short tiles, and the
	 * battery icon in the header: the bolt while the meter gives power, as on USB (user, 23-12-2026: only that matters). Shown on the e-ink screen only with a generic library
	 * that has GenericESP32Firmware::DisplayStatus (build flag NFH_EINK_STATUS); logged in any case.
	 */
	void ShowP1Status(p1base_status_t status, const P1Data *data)
	{
		// The other device in the lower socket, not this module: "lezer uit" read as if this P1 reader were off.
		const char *secondReader = p1base_external_reader_requests() ? "ja" : "nee";
		std::string bigLabel, bigValue, bigUnit;
		std::vector<std::pair<std::string, std::string>> tiles;

		if (data != nullptr && (status == P1BASE_OK || status == P1BASE_DSMR23 || status == P1BASE_SUPPLY_SAGGING))
		{
			// screen 8: P1 overview
			bigLabel = "stroom";
			if (data->e_use__kW >= 0 && data->e_ret__kW >= 0)
			{
				bigValue = Decimal(data->e_use__kW - data->e_ret__kW, 2);
				bigUnit = "kW";
			}
			else
			{
				bigValue = "-";
			}
			tiles = {{"DSMR", DsmrVersion(data->dsmrVersion)}, {"2e lezer", secondReader}};
		}
		else
		{
			// screen 9: what is wrong and what to do. No voltage: "geen meter 0,4 V" read as a measured value, and it means
			// nothing to a user (23-12-2026); it is in the log and on the server (p1_meter__V).
			bigLabel = "slimme meter";
			bigValue = p1base_status_text(status);
			tiles = {{p1base_advice_text(status), ""}}; // a tile without a value: a line of advice
		}

		ESP_LOGI("P1", "screen: %s %s %s; %u tiles; supply: %s", bigLabel.c_str(), bigValue.c_str(), bigUnit.c_str(),
				 static_cast<unsigned>(tiles.size()), p1base_supply_text());
#ifdef NFH_EINK_STATUS
		Screen::Status screen;
		screen.device = "P1";
		screen.bigLabel = bigLabel;
		screen.bigValue = bigValue;
		screen.bigUnit = bigUnit;
		screen.tiles = tiles;
		if (p1base_meter_can_charge())
			screen.battery = 5; // bolt: power from outside; otherwise the generic firmware chooses (bars, USB, BatteryBASE)
		GenericESP32Firmware::DisplayStatus(screen);
#endif
	}

	/**
	 * The meter was found and is being read: replaces the last overview ("niet gevonden" or an old reading), which would
	 * otherwise come back for a moment when the menu closes. While the menu is open it is only stored, and drawn when
	 * the menu closes; the reading itself replaces it.
	 */
	void ShowReadingMeter()
	{
#ifdef NFH_EINK_STATUS
		Screen::Status screen;
		screen.device = "P1";
		screen.bigLabel = "slimme meter";
		screen.bigValue = "wordt gelezen";
		screen.tiles = {{"even geduld", ""}};
		GenericESP32Firmware::DisplayStatus(screen);
#endif
	}

	/** What the P1-BASE saw and set, to follow the charging on the server; also in a round without a telegram. */
	void AddP1BaseMeasurements()
	{
		Measurements::Measurement::AddFormatter("p1_meter__V", "%.2f");
		Measurements::Measurement::AddFormatter("p1_charge_set__A", "%.2f");
		Measurements::Measurement meter("p1_meter__V", p1base_meter_voltage());
		secureUploadQueue.AddMeasurement(meter);
		Measurements::Measurement charge("p1_charge_set__A", p1base_charge_current());
		secureUploadQueue.AddMeasurement(charge);
	}

	bool s_readTried = false;  // the meter was read in this start
	bool s_telegramOk = false; // ... and it answered the last time

	/** After a read attempt: charging level, the generic firmware's power state, the screen and the measurements. */
	void AfterRead(bool telegramOk, float dsmrVersion, const P1Data *data)
	{
		s_readTried = true;
		s_telegramOk = telegramOk;
		auto status = p1base_after_read(telegramOk, dsmrVersion);
		M5CoreInkSpecific::SetOtherCharger(p1base_meter_can_charge());
		ShowP1Status(status, data);
		AddP1BaseMeasurements();
		p1base_read_done();
	}
} // namespace
#endif // NFH_BOARD_P1BASE_V3

// function to read P1 port and store message in a buffer
void readP1Task(void *taskInfo)
{
	// Add formatters for all the measurements.
	Measurements::Measurement::AddFormatter("e_use_lo_cum__kWh", "%.3f");
	Measurements::Measurement::AddFormatter("e_use_hi_cum__kWh", "%.3f");
	Measurements::Measurement::AddFormatter("e_ret_lo_cum__kWh", "%.3f");
	Measurements::Measurement::AddFormatter("e_ret_hi_cum__kWh", "%.3f");
	Measurements::Measurement::AddFormatter("g_use_cum__m3", "%.3f");
	Measurements::Measurement::AddFormatter("dsmr_version__cat", "%.1f");
	Measurements::Measurement::AddFormatter("meter_code__str", "%s");

	uint16_t e_meter_interval__s = 10;			// 10 [s]
	uint16_t g_meter_interval__s = 1 * 60 * 60; // 1 [h] * 60 [min/h] * 60 [s/min]
	uint16_t parse_interval__s = static_cast<uint16_t>(Scheduler::ShortestInterval()); // 5 or 15 min: see main.cpp

	P1Data result = p1Read();
	AddReadDiagnosis();

	if (result.dsmrVersion == P1_UNKNOWN)
	{
		ESP_LOGI("P1", "incorrect p1 message");
#if P1_HAS_LEDS
		GenericESP32Firmware::BlinkLED(RED_LED_D1_ERROR, 2);
#endif
#ifdef NFH_BOARD_P1BASE_V3
		AfterRead(false, P1_UNKNOWN, nullptr);
#endif
		// Exit the function early since there is no good data
        return;
	}

	time_t e_time_t = TIME_UNKNOWN;
	if (result.dsmrVersion >= 4.0)
	{
		std::string eTimestampStr(result.dsmrTimestamp_e);
		ESP_LOGD("P1", "eTimestampStr: %s", eTimestampStr.c_str());
		if (result.dsmrVersion >= 5.0)
		{
			e_meter_interval__s = 1; // 1 [s]
		}
		e_time_t = parseDsmrTimestamp(LATEST_E_TIMESTAMP, eTimestampStr, deviceTime(), e_meter_interval__s, parse_interval__s);
	}
	if (result.dsmrVersion >= 4.0)
		AddMeterTime("e_meter_time__str", result.dsmrTimestamp_e, e_time_t);
	if (e_time_t != TIME_UNKNOWN && result.arrival_us != 0)
	{
		s_telegramAt_us = result.arrival_us;
		s_telegramMeterTime = e_time_t;
		ReportMeterClockSkew();
	}
	std::string gTimestampStr(result.dsmrTimestamp_g);
	ESP_LOGD("P1", "gTimestampStr: %s", gTimestampStr.c_str());
	if (result.dsmrVersion >= 5.0)
	{
		g_meter_interval__s = 5 * 60; // 5 [min] * 60 [s/min]
	}
	time_t g_time_t = parseDsmrTimestamp(LATEST_G_TIMESTAMP, gTimestampStr, deviceTime(), g_meter_interval__s, parse_interval__s);
	AddMeterTime("g_meter_time__str", gTimestampStr, g_time_t);

	ESP_LOGD("P1", "meter code (hex-encoded): %s", result.meter_code__hex);

	std::string meter_code = hexToNormalString(result.meter_code__hex);
	if (meter_code.empty())
	{
		ESP_LOGE("P1", "meter code (hex-decoded): is empty!");
	}
	else
	{
		ESP_LOGD("P1", "meter code (hex-decoded): %s", meter_code.c_str());
	}

	if (result.dsmrVersion < 4.0 || e_time_t == TIME_UNKNOWN)
	{
		// for smart meters with version DSMR 2 and 3, no timestamps are available for the electricity meter readings;
		// also, if for some reason, timestamp parsing for DSMR4 and up is not going ok, then upload with device timestamps (second best for accuracy)
		// so, make the Measurement use the device timestamp by NOT specifying a timestamp: the scheduled time of the round
		// (RTC, whole minutes), as every NeedForHeat device does for what it measures itself; not the exact second
		AddReading("e_use_lo_cum__kWh", result.e_use_lo_cum__kWh, 0);
		AddReading("e_use_hi_cum__kWh", result.e_use_hi_cum__kWh, 0);
		AddReading("e_ret_lo_cum__kWh", result.e_ret_lo_cum__kWh, 0);
		AddReading("e_ret_hi_cum__kWh", result.e_ret_hi_cum__kWh, 0);
		Measurements::Measurement dsmr_version__cat("dsmr_version__cat", result.dsmrVersion);

		secureUploadQueue.AddMeasurement(dsmr_version__cat);

		if (!meter_code.empty())
		{
			Measurements::Measurement meter_code__str("meter_code__str", meter_code.c_str());
			secureUploadQueue.AddMeasurement(meter_code__str);
		}
	}
	else
	{
		// for smart meters with version DSMR 4 and up, up timestamps are availeble for the electricity meter readings;
		// so, make the Measurement use the smart meter timetamp by specifying its parsed timestamp
		AddReading("e_use_lo_cum__kWh", result.e_use_lo_cum__kWh, e_time_t);
		AddReading("e_use_hi_cum__kWh", result.e_use_hi_cum__kWh, e_time_t);
		AddReading("e_ret_lo_cum__kWh", result.e_ret_lo_cum__kWh, e_time_t);
		AddReading("e_ret_hi_cum__kWh", result.e_ret_hi_cum__kWh, e_time_t);
		Measurements::Measurement dsmr_version__cat("dsmr_version__cat", result.dsmrVersion, e_time_t);

		secureUploadQueue.AddMeasurement(dsmr_version__cat);
		if (!meter_code.empty())
		{
			Measurements::Measurement meter_code__str("meter_code__str", meter_code.c_str(), e_time_t);
			secureUploadQueue.AddMeasurement(meter_code__str);
		}
	}
	if (g_time_t != TIME_UNKNOWN)
	{
		// only upload gas meter values if the timestamp is proper (e.g., not when result.timeGasMeasurement == "632525252525S")
		AddReading("g_use_cum__m3", result.g_use_cum__m3, g_time_t);
	}
#if P1_HAS_LEDS
	GenericESP32Firmware::BlinkLED(GREEN_LED_D2_STATUS, 2);
#endif
#ifdef NFH_BOARD_P1BASE_V3
	AfterRead(true, result.dsmrVersion, &result);
#endif
}

#ifdef NFH_BOARD_P1BASE_V3
static constexpr const char *NVS_WAIT_UNTIL = "p1_wait_until";

/** What is stored about the last wait for a meter (see MeterWait). */
static int64_t StoredWait()
{
	uint32_t stored = 0;
	return NVS::Get("nfh_storage", NVS_WAIT_UNTIL, stored) == ESP_OK ? static_cast<int64_t>(stored) : MeterWait::UNKNOWN;
}

/** The power button, plugging in USB, a reset or flashing: such a start opens the menu instead of reading the meter. */
static bool StartedByHand()
{
	return esp_reset_reason() == ESP_RST_POWERON && !rtc_woken_by_alarm();
}

/**
 * The wait for a meter (WaitForMeter) starts when the menu has closed. Plugged in while the menu is open: close it and
 * read the meter now, but leave a submenu (e.g. switching off) alone until it is closed.
 */
static void WatchCableInMenu(void *)
{
	bool wasAbsent = !p1base_meter_power();
	while (true)
	{
		vTaskDelay(pdMS_TO_TICKS(2000));
		if (!p1base_meter_power())
		{
			wasAbsent = true;
			continue;
		}
		if (!wasAbsent)
			continue;
		vTaskDelay(pdMS_TO_TICKS(1000)); // a plug that is being pushed in makes contact more than once
		if (!p1base_meter_power())
			continue;
		if (DeviceMenu::IsOpen())
		{
			if (DeviceMenu::IdleBeforePowerOff_s() > 30)
				continue; // in a submenu
			ESP_LOGI("P1", "power on the P1 cable with the menu open: reading the meter now");
			ShowReadingMeter(); // drawn when the menu closes
			DeviceMenu::Close();
			Scheduler::RequestRunNow();
		}
		wasAbsent = false;
	}
}

void P1ReadAtStart()
{
	xTaskCreate(WatchCableInMenu, "p1_cable", 4096, nullptr, 2, nullptr);

	const int64_t stored = StoredWait();
	const bool meterWasGone = stored == MeterWait::UNKNOWN || stored > MeterWait::ANSWERED_NO_POWER;
	// Switched off on purpose or with an empty battery, for example to send it to a participant: perhaps weeks ago.
	const bool wasSwitchedOff = RoundTrace::Previous() == RoundTrace::SwitchedOff;
	if (!StartedByHand() || !(meterWasGone || wasSwitchedOff) || !p1base_meter_power())
		return;
	ESP_LOGI("P1", "started by hand on the meter after a time without: reading it now instead of the menu");
	ShowReadingMeter();
	DeviceMenu::Close();
	Scheduler::RequestRunNow();
}

/**
 * Without a meter: stay on for 10 minutes (on USB: almost all the time) and read it as soon as there is power or data on the P1 cable
 * (see MeterWait). Data is requested all that time: a DSMR 2/3 meter gives no power, nor does a cable of 4 wires (26-12-2026: such a
 * meter was plugged in again and nothing happened). Returns true when a round has to start now.
 */
static bool WaitForMeter(time_t nextRound)
{
	constexpr uint32_t STEP_MS = 2000;
	static bool newStart = true;
	static int roundsWithoutTelegram = 0; // started by data on the cable
	if (s_telegramOk)
		roundsWithoutTelegram = 0;

	const int64_t stored = StoredWait();
	MeterWait::Round round = {};
	round.now = time(nullptr);
	round.storedUntil = stored;
	round.readTried = s_readTried;
	round.telegramOk = s_telegramOk;
	round.newStartByHand = newStart && StartedByHand();
	round.newStartOnUsb = newStart && M5CoreInkSpecific::ExternalPower();
	round.meterPower = p1base_meter_power();
	newStart = false;

	int64_t until = 0;
	const auto action = MeterWait::Decide(round, until);
	if (until != stored && until >= 0)
		NVS::Set("nfh_storage", NVS_WAIT_UNTIL, static_cast<uint32_t>(until));
	if (action == MeterWait::Action::NONE)
		return false;

	bool startRound = action == MeterWait::Action::READ_NOW;
	if (!startRound)
	{
		const int64_t end = MeterWait::EndInRound(until, nextRound);
		ESP_LOGI("P1", "no meter: staying on for up to %d s", static_cast<int>(end - round.now));
		p1ListenStart();
		while (!startRound && time(nullptr) < end)
		{
			if (Scheduler::DelayOrRunNow(pdMS_TO_TICKS(STEP_MS)))
			{
				p1ListenStop();
				p1base_read_done();
				return true; // "Nu meten"
			}
			// Twice: a plug that is being pushed in makes contact more than once.
			if (p1base_meter_power())
			{
				vTaskDelay(pdMS_TO_TICKS(1000));
				startRound = p1base_meter_power();
			}
			if (!startRound && MeterWait::DataFromMeter(p1ListenBytes(), roundsWithoutTelegram))
			{
				roundsWithoutTelegram++;
				vTaskDelay(pdMS_TO_TICKS(1000)); // the plug may still be moving
				startRound = true;
			}
		}
		p1ListenStop();
		p1base_read_done(); // stayed on for this, not because of USB
	}
	if (startRound)
	{
		ESP_LOGI("P1", "power or data on the P1 cable: reading the meter now");
		ShowReadingMeter();
		Scheduler::RequestRunNow();
	}
	return startRound;
}

/**
 * Keep the CoreInk on to charge from the P1 port until 70 s before the next round. Runs after the upload (a hook of
 * the scheduler): in the P1 task it held the upload back for almost 9 minutes, also the first one after provisioning.
 * The 70 s make sure the scheduler still tries to power off: if that fails, the CoreInk is on USB (see
 * p1base_read_done()). The result goes with the next upload.
 */
bool P1ChargeWindow(time_t nextRound)
{
	ReportMeterClockSkew(); // when the NTP sync of this round came after the telegram
	if (WaitForMeter(nextRound))
		return true;
	if (p1base_charge_current() <= 0)
		return false;
	const time_t start = time(nullptr);
	const bool stopped = p1base_charge_window(nextRound - 70, [](uint32_t ms) { return Scheduler::DelayOrRunNow(pdMS_TO_TICKS(ms)); });
	p1base_read_done();
	const int seconds = static_cast<int>(time(nullptr) - start);
	if (seconds > 0)
	{
		Measurements::Measurement::AddFormatter("p1_charge_window__s", "%d");
		Measurements::Measurement::AddFormatter("p1_charge_end__V", "%.2f");
		Measurements::Measurement duration("p1_charge_window__s", seconds);
		secureUploadQueue.AddMeasurement(duration);
		Measurements::Measurement cell("p1_charge_end__V", p1base_cell_voltage()); // still charging: above the resting voltage
		secureUploadQueue.AddMeasurement(cell);
	}
	return stopped;
}
#endif
