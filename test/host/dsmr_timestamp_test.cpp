// Host test of the conversion of DSMR timestamps to UTC (src/dsmr_timestamp.cpp), around both changes of the clock, for
// meters with (DSMR 4, 5) and without (DSMR 2, 3) S/W in the timestamp, on a device that stays on and on one that is off
// between rounds (a CoreInk on battery: only NVS survives). Run: sh test/host/run.sh
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <nvs_flash.h>

/**
 * mktime() as in the ESP32's C library (picolibc, newlib): in the hour that comes twice, tm_isdst -1 stays -1 for the
 * caller to decide. glibc picks one.
 */
static time_t DeviceMktime(struct tm *t)
{
    if (t->tm_isdst >= 0)
        return mktime(t);
    struct tm summer = *t, winter = *t;
    summer.tm_isdst = 1;
    winter.tm_isdst = 0;
    const time_t a = mktime(&summer), b = mktime(&winter);
    if (a != b && summer.tm_isdst == 1 && winter.tm_isdst == 0 && summer.tm_hour == winter.tm_hour)
    {
        t->tm_isdst = -1;
        return b;
    }
    return mktime(t);
}
#define mktime DeviceMktime
#include "../../src/dsmr_timestamp.cpp"
#undef mktime

#include <telegram_arrival.h>

static int s_failed = 0;

static void Check(bool ok, const char *what)
{
    if (ok)
        return;
    s_failed++;
    printf("FAILED: %s\n", what);
}

static void PowerCycle()
{
    for (int i = 0; i < 2; i++)
    {
        latestCorrectUnixTime[i] = TIME_UNKNOWN;
        initializedLatestCorrectUnixTime[i] = false;
        latestCorrectTimeRepeats[i] = UNKNOWN_VALUE;
        initializedLatestCorrectTimeRepeats[i] = false;
    }
}

static std::string MeterText(time_t utc, bool flag)
{
    DutchTimeZone dutch;
    struct tm t = {};
    localtime_r(&utc, &t);
    char text[20];
    strftime(text, sizeof(text), "%y%m%d%H%M%S", &t);
    return std::string(text) + (flag ? (t.tm_isdst ? "S" : "W") : "");
}

/** A round every round_s for 8 hours around a change of the clock; the meter shows a new reading lag_s late. */
static void Around(const char *what, time_t change, int meterInterval_s, int lag_s, bool flag, bool offBetweenRounds, int8_t key, int round_s)
{
    g_nvs.clear();
    PowerCycle();
    int wrong = 0;
    for (time_t now = change - 4 * 3600; now < change + 4 * 3600; now += round_s)
    {
        if (offBetweenRounds)
            PowerCycle();
        const time_t reading = (now - lag_s) / meterInterval_s * meterInterval_s;
        const time_t parsed = parseDsmrTimestamp(key, MeterText(reading, flag), now, meterInterval_s, round_s);
        if (parsed != reading)
        {
            wrong++;
            printf("  %s: at %ld the reading of %ld became %ld\n", what, (long)now, (long)reading, (long)parsed);
        }
        Check(getenv("TZ") != nullptr && std::string(getenv("TZ")) == "UTC", "the time zone is UTC again after a conversion");
    }
    Check(wrong == 0, what);
}

int main()
{
    setenv("TZ", "UTC", 1);
    tzset();
    const time_t autumn = 1792890000; // 25-10-2026 01:00 UTC: 03:00 becomes 02:00
    const time_t spring = 1774746000; // 29-03-2026 01:00 UTC: 02:00 becomes 03:00

    for (int round : {300, 600, 900}) // with power from outside, up to v2.0.0-rc.7, on battery
    for (bool off : {false, true})
        for (time_t change : {autumn, spring})
        {
            const std::string where = std::string(change == autumn ? "autumn" : "spring") + (off ? ", off between rounds" : ", stays on") + ", every " + std::to_string(round) + " s";
            for (int lag : {0, 300})
                Around(("DSMR 2/3 gas, " + where + ", lag " + std::to_string(lag)).c_str(), change, 3600, lag, false, off, LATEST_G_TIMESTAMP, round);
            Around(("DSMR 4 gas, " + where).c_str(), change, 3600, 300, true, off, LATEST_G_TIMESTAMP, round);
            Around(("DSMR 5 gas, " + where).c_str(), change, 300, 60, true, off, LATEST_G_TIMESTAMP, round);
            Around(("DSMR 4 electricity, " + where).c_str(), change, 10, 0, true, off, LATEST_E_TIMESTAMP, round);
            Around(("DSMR 5 electricity, " + where).c_str(), change, 1, 0, true, off, LATEST_E_TIMESTAMP, round);
        }
    Check(g_nvsErrors == 0, "every key fits in NVS (15 characters)");

    // The first test with a P1-BASE: 23-12-2026 10:20:50 is 09:20:50 UTC.
    Check(parseDsmrTimestamp(LATEST_E_TIMESTAMP, "261223102050W", 0, 1, 600) == 1798017650, "winter time is UTC+1");
    Check(parseDsmrTimestamp(LATEST_G_TIMESTAMP, "632525252525S", 0, 300, 600) != 0, "an impossible gas time does not crash");
    Check(parseDsmrTimestamp(LATEST_G_TIMESTAMP, "", 0, 300, 600) == TIME_UNKNOWN, "no gas time is unknown");

    // The time zone in the way that kept the CoreInk off: an alarm written with localtime() after a conversion.
    const time_t alarm = 1798018200; // 09:30 UTC
    Check(localtime(&alarm)->tm_hour == 9, "an RTC alarm after a conversion is in UTC");

    TelegramArrival arrival = {};
    telegram_arrival_note(&arrival, 0, 5);
    telegram_arrival_note(&arrival, 120, 10);
    telegram_arrival_note(&arrival, 120, 20);
    telegram_arrival_note(&arrival, 300, 1000);
    Check(telegram_arrival_at(&arrival, 0) == 10 && telegram_arrival_at(&arrival, 119) == 10, "the first bytes");
    Check(telegram_arrival_at(&arrival, 120) == 1000, "a telegram after a partial one");
    Check(telegram_arrival_at(&arrival, 300) == 0, "not received");

    printf(s_failed ? "%d checks failed\n" : "dsmr_timestamp_test: all passed\n", s_failed);
    return s_failed ? 1 : 0;
}
