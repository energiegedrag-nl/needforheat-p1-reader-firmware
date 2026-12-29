// Host test of reading the values from a P1 telegram, per DSMR version. See run.sh. Made-up meters and readings, in the
// formats of the P1 companion standards.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <telegram_parse.h>

static int s_failed = 0;

static void Check(bool ok, const std::string &what)
{
    if (!ok)
    {
        printf("FAILED: %s\n", what.c_str());
        s_failed++;
    }
}

static bool Near(double a, double b) { return std::fabs(a - b) < 0.0005; }

static const std::string ELECTRICITY = "1-0:1.8.1(001234.567*kWh)\r\n1-0:1.8.2(002345.678*kWh)\r\n"
                                       "1-0:2.8.1(000012.345*kWh)\r\n1-0:2.8.2(000023.456*kWh)\r\n"
                                       "1-0:1.7.0(00.321*kW)\r\n1-0:2.7.0(00.000*kW)\r\n";
static const std::string CODE = "4530303739"; // E0079

static int Parse(const std::string &telegram, bool dsmr2or3, P1Data &data)
{
    initializeP1Data(&data);
    return p1StringToStruct(telegram.c_str(), dsmr2or3, &data);
}

static void CheckElectricity(const P1Data &data, const std::string &which)
{
    Check(Near(data.e_use_lo_cum__kWh, 1234.567) && Near(data.e_use_hi_cum__kWh, 2345.678), which + ": used");
    Check(Near(data.e_ret_lo_cum__kWh, 12.345) && Near(data.e_ret_hi_cum__kWh, 23.456), which + ": returned");
    Check(Near(data.e_use__kW, 0.321) && Near(data.e_ret__kW, 0), which + ": power");
    Check(CODE == data.meter_code__hex, which + ": meter code");
}

int main()
{
    P1Data data;

    const std::string dsmr2 = "/XXX3TEST\r\n\r\n0-0:42.0.0(" + CODE + "303030303030)\r\n" + ELECTRICITY;
    Check(Parse(dsmr2 + "7-0:23.1.0(101228160000)(00123.456)\r\n!", true, data) == P1_READ_OK, "DSMR 2: read");
    Check(Near(data.dsmrVersion, 2.2), "DSMR 2: version");
    CheckElectricity(data, "DSMR 2");
    Check(Near(data.g_use_cum__m3, 123.456), "DSMR 2: gas"); // was written to a random place in memory
    Check(!strcmp(data.dsmrTimestamp_g, "101228160000"), "DSMR 2: gas time");
    Check(Parse(dsmr2 + "!", true, data) == P1_ERROR_GAS_READING_NOT_FOUND, "DSMR 2 without gas");
    CheckElectricity(data, "DSMR 2 without gas");

    const std::string dsmr3 = "/XXX5TEST\r\n\r\n0-0:96.1.1(" + CODE + "303030303030)\r\n" + ELECTRICITY;
    Check(Parse(dsmr3 + "0-1:24.3.0(121030140000)(00)(60)(1)(0-1:24.2.1)(m3)\r\n(00234.567)\r\n!", true, data) == P1_READ_OK,
          "DSMR 3: read");
    Check(Near(data.dsmrVersion, 3.0), "DSMR 3: version");
    CheckElectricity(data, "DSMR 3");
    Check(Near(data.g_use_cum__m3, 234.567) && !strcmp(data.dsmrTimestamp_g, "121030140000"), "DSMR 3: gas and its time");

    for (const char *version : {"40", "42", "50"})
    {
        const std::string which = std::string("DSMR ") + version;
        const std::string telegram = std::string("/XXX5TEST\r\n\r\n1-3:0.2.8(") + version + ")\r\n0-0:1.0.0(261229101500W)\r\n0-0:96.1.1(" +
                                     CODE + "303030303030)\r\n" + ELECTRICITY;
        Check(Parse(telegram + "0-1:24.2.1(261229100000W)(00345.678*m3)\r\n!", false, data) == P1_READ_OK, which + ": read");
        Check(Near(data.dsmrVersion, atoi(version) / 10.0), which + ": version");
        CheckElectricity(data, which);
        Check(!strcmp(data.dsmrTimestamp_e, "261229101500W"), which + ": time");
        Check(Near(data.g_use_cum__m3, 345.678) && !strcmp(data.dsmrTimestamp_g, "261229100000W"), which + ": gas and its time");
        Check(Parse(telegram + "!", false, data) == P1_ERROR_GAS_READING_NOT_FOUND, which + " without gas");
        CheckElectricity(data, which + " without gas");
        Check(data.g_use_cum__m3 == P1_UNKNOWN && data.dsmrTimestamp_g[0] == 0, which + " without gas: unknown");
    }

    Check(Parse("/XXX5TEST\r\n" + ELECTRICITY + "!", false, data) == P1_ERROR_DSMR_NOT_FOUND && data.dsmrVersion == P1_UNKNOWN,
          "115200 b/s without a version");
    Check(Parse("/XXX4TEST\r\n!", true, data) == P1_ERROR_DSMR_NOT_FOUND, "9600 b/s with an unknown start");
    Check(Parse("/XXX5TEST\r\n1-3:0.2.8(50)\r\n1-0:1.8.1(00", false, data) != P1_READ_OK && data.meter_code__hex[0] == 0,
          "a telegram that breaks off");

    // 7E1 read as 8N1: the parity ends up in the highest bit.
    const std::string plain = "/XXX5TEST\r\n\r\n1-3:0.2.8(50)\r\n0-0:1.0.0(261229101500W)\r\n0-0:96.1.1(" + CODE + "303030303030)\r\n" + ELECTRICITY + "!1234\r\n";
    std::string parity = plain;
    for (char &c : parity)
        if (__builtin_popcount(static_cast<unsigned char>(c)) % 2)
            c = static_cast<char>(c | 0x80);
    std::string repaired = parity;
    Check(telegram_strip_parity(reinterpret_cast<uint8_t *>(&repaired[0]), repaired.size()) && repaired == plain, "7E1: repaired");
    repaired = parity;
    repaired[20] = static_cast<char>(repaired[20] ^ 1);
    Check(telegram_strip_parity(reinterpret_cast<uint8_t *>(&repaired[0]), repaired.size()), "7E1 with one damaged character");
    std::string untouched = plain;
    Check(!telegram_strip_parity(reinterpret_cast<uint8_t *>(&untouched[0]), untouched.size()) && untouched == plain, "8N1 stays as it is");
    std::string noise(500, 0);
    for (size_t i = 0; i < noise.size(); i++)
        noise[i] = static_cast<char>(i * 151 + (i >> 3) * 31);
    const std::string before = noise;
    Check(!telegram_strip_parity(reinterpret_cast<uint8_t *>(&noise[0]), noise.size()) && noise == before, "noise stays as it is");
    Check(!telegram_strip_parity(nullptr, 0), "nothing received");
    Check(!strcmp(p1ProblemName(P1_ERROR_CRC), "wrong CRC") && !strcmp(p1ProblemName(P1_READ_OK), "ok"), "names of problems");

    printf(s_failed ? "%d checks failed\n" : "telegram_parse_test: all passed\n", s_failed);
    return s_failed ? 1 : 0;
}
