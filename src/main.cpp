
#include <generic_esp_32.hpp>
#include <generic_tasks.hpp>
#include <scheduler.hpp>
#include <p1.hpp>
#include <p1base_v3.h>
#ifdef M5STACK_COREINK
#include <specific_m5coreink/battery_voltage.hpp>
#endif
#include <util/buttons.hpp>
#include <util/error.hpp>

#ifdef CONFIG_PERFORM_UNIT_TESTS
#include <dsmr_timestampTest.hpp>
#endif

constexpr const char *DEVICE_TYPE_NAME = "nfh-p1-reader-firmware";

constexpr const gpio_num_t BUTTON_WIFI_RESET = GPIO_NUM_12;
constexpr const gpio_num_t LED_WIFI_RESET = GPIO_NUM_14;

/** Name of the task that reads the meter, in the scheduler. */
constexpr const char *P1_TASK_NAME = "uart_read_p1";

#ifndef CONFIG_NFH_STRESS_TEST
// On the quarters of an hour, for the dynamic tariffs per quarter: every 15 minutes on battery, every 5 minutes with power
// from outside (the meter or USB). The CoreInk starts again for each round, so it follows a change of power in the next.

/**
 * The generic tasks on the quarters too: at their own 10 minutes they would wake the CoreInk in between. Before
 * Initialize(), which compares the intervals with those last reported to the server.
 */
static void SetGenericIntervals()
{
	for (const char *name : {"Heartbeat task", "Battery voltage task"})
		if (Scheduler::Task *task = Scheduler::GetTask(name))
			task->interval_s = Scheduler::Interval::MINUTES_15;
}

/** After Initialize(), which reads the battery and whether the meter charged it last time. */
static void ReadMoreOftenWithPower()
{
#ifdef M5STACK_COREINK
	BatteryMonitor::Reading battery;
	const bool power = !M5CoreInkSpecific::GetBatteryReading(battery) || battery.usb;
#else
	const bool power = true; // always on USB power
#endif
	Scheduler::Task *task = Scheduler::GetTask(P1_TASK_NAME);
	if (task != nullptr && power)
		task->interval_s = Scheduler::Interval::MINUTES_5;
}
#endif

extern "C" void app_main(void)
{
#ifdef NFH_BOARD_P1BASE_V3
	// First thing at boot: P1 charging off (G14 before G25) until the first read decides otherwise.
	p1base_init();
#endif

#ifdef CONFIG_PERFORM_UNIT_TESTS
	performTestSequence();

	/**
	 * to test discard erroneous gas meter readings give a wrong value to result.timeGasMeasurment
	 * example:
	 * result.timeGasMeasurement = "632525252525S";
	 */

#endif

#ifndef NFH_BOARD_P1BASE_V3
	// twomes-p1-gateway-hardware only: on a CoreInk, G12 is the power-hold pin and G14 is used by the P1-BASE v3.
	// Configure Wi-Fi reset button.
	gpio_config_t gpioConfigIn = {};
	gpioConfigIn.intr_type = GPIO_INTR_NEGEDGE;
	gpioConfigIn.mode = GPIO_MODE_INPUT;
	gpioConfigIn.pin_bit_mask = 1 << BUTTON_WIFI_RESET;
	gpioConfigIn.pull_down_en = GPIO_PULLDOWN_DISABLE;
	gpioConfigIn.pull_up_en = GPIO_PULLUP_ENABLE;
	gpio_config(&gpioConfigIn);

	auto err = Buttons::ButtonPressHandler::AddButton(BUTTON_WIFI_RESET, "Wi-Fi reset", 0, nullptr, GenericESP32Firmware::ResetWireless);
	Error::CheckAppendName(err, "Main", "An error occured when adding BUTTON_WIFI_RESET to handler");

	// Configure Wi-Fi reset LED.
	gpio_config_t gpioConfigOut = {};
	gpioConfigOut.intr_type = GPIO_INTR_DISABLE;
	gpioConfigOut.mode = GPIO_MODE_OUTPUT;
	gpioConfigOut.pin_bit_mask = 1 << LED_WIFI_RESET;
	gpio_config(&gpioConfigOut);

	GenericESP32Firmware::SetResetWirelessLED(LED_WIFI_RESET);
#endif

#ifdef CONFIG_NFH_STRESS_TEST
	Scheduler::AddTask(readP1Task, P1_TASK_NAME, 16384, NULL, 10, Scheduler::Interval::MINUTES_2);
#else
	Scheduler::AddTask(readP1Task, P1_TASK_NAME, 16384, NULL, 10, Scheduler::Interval::MINUTES_15); // with power: see ReadMoreOftenWithPower()
#endif

	// Add the generic tasks to the scheduler,
	// heartbeat, timesync and optionally presence detection and OTA updates.
	GenericTasks::AddTasksToScheduler();
#ifndef CONFIG_NFH_STRESS_TEST
	SetGenericIntervals();
#endif

#ifdef NFH_BOARD_P1BASE_V3
	// Header of the provisioning screen; without it that screen never shows "Uit / Zet aan" when switched off.
	GenericESP32Firmware::SetShortName("P1-lezer"); // as in needforheat-manuals short_names.json
	// Until the first round has seen the meter: no hours left, which made the app ask to connect USB right after pairing.
	M5CoreInkSpecific::ExpectOtherCharger();
#endif

	GenericESP32Firmware::Initialize(DEVICE_TYPE_NAME);
#ifndef CONFIG_NFH_STRESS_TEST
	ReadMoreOftenWithPower();
#endif

#ifdef NFH_BOARD_P1BASE_V3
	// The generic firmware set up I2C for the CoreInk's RTC: now detect a BatteryBASE and dim the P1-BASE LEDs.
	p1base_init_i2c();
	Scheduler::SetBeforePowerOff(P1ChargeWindow); // charge from the meter after the round, when it is uploaded
#endif

	// Start the scheduler.
	Scheduler::Start();
}
