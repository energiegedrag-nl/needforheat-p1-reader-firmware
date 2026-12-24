// Host test of finding a telegram in the bytes from the P1 port. See run.sh.
#include <cstdio>
#include <string>

#include <telegram_find.h>

static int s_failed = 0;

static void Check(bool ok, const char *what)
{
    if (!ok)
    {
        printf("FAILED: %s\n", what);
        s_failed++;
    }
}

static bool Find(const std::string &data, size_t maxLength, std::string &found)
{
    size_t start = 0, length = 0;
    if (!telegram_find(data.data(), data.size(), maxLength, &start, &length))
        return false;
    found = data.substr(start, length);
    return true;
}

int main()
{
    std::string found;
    Check(Find("1.8.1(0\r\n!ABCD\r\n/KFM5 x\r\n!1234\r\n/KFM5 y\r\n!", 100, found) && found == "/KFM5 x\r\n!",
          "the first whole telegram after a partial one");
    Check(!Find("", 100, found), "nothing received");
    Check(!Find("noise", 100, found), "no start");
    Check(!Find("!AB12 /KFM5 x", 100, found), "no end after the start");
    Check(Find("/234!", 5, found) && found == "/234!", "exactly the longest length");
    Check(!Find("/2345!", 5, found), "one longer is refused");
    Check(!Find("/" + std::string(3000, 'x') + "!", 2047, found), "a lost end: longer than the buffer");
    Check(Find(std::string("a\0b/x!", 6), 10, found) && found == "/x!", "a zero byte before the telegram");

    size_t start = 0, length = 0;
    const char beyond[] = "/abc!";
    Check(!telegram_find(beyond, 4, 100, &start, &length), "does not look beyond the received bytes");

    printf(s_failed ? "%d checks failed\n" : "telegram_find_test: all passed\n", s_failed);
    return s_failed ? 1 : 0;
}
