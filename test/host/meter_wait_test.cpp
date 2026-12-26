// Host test of MeterWait (include/meter_wait.hpp): see run.sh.
#include <cstdio>
#include <meter_wait.hpp>

using namespace MeterWait;

static int s_failed = 0;

static void Check(bool ok, const char *what)
{
	if (!ok)
	{
		s_failed++;
		printf("FAILED: %s\n", what);
	}
}

int main()
{
	const int64_t t = 1798051200;
	int64_t until = -1;

	Check(Decide({t, 0, true, true, false, true}, until) == Action::NONE && until == 0, "the meter answers");
	Check(Decide({t, t - 50, true, true, false, true}, until) == Action::NONE && until == 0, "the meter answers again: forget the wait");
	Check(Decide({t, 0, true, true, false, false}, until) == Action::NONE && until == ANSWERED_NO_POWER, "DSMR 2/3: answers without power");
	Check(Decide({t, ANSWERED_NO_POWER, true, false, false, false}, until) == Action::WAIT && until == t + WAIT_S, "a DSMR 2/3 meter disappeared");

	Check(Decide({t, 0, true, false, false, false}, until) == Action::WAIT && until == t + WAIT_S, "the meter disappeared");
	const int64_t stored = until;
	Check(Decide({t + 300, stored, true, false, false, false}, until) == Action::WAIT && until == stored, "next round: the rest of the wait");
	Check(Decide({t + 900, stored, true, false, false, false}, until) == Action::NONE && until == stored, "no second wait");
	Check(Decide({t + 90000, stored, true, false, false, false}, until) == Action::NONE, "nor a day later");
	Check(Decide({t + 900, stored, true, false, true, false}, until) == Action::WAIT && until == t + 900 + WAIT_S, "a start by hand waits again");
	Check(Decide({t + 900, stored, true, false, false, true}, until) == Action::NONE, "power but no data: rounds as usual");

	Check(Decide({t, ANSWERED_NO_POWER, false, false, true, false}, until) == Action::NONE, "menu only, DSMR 2/3 answered last time");
	// 23-12-2026, v2.0.0-rc.9: flashed on the desk, so the start opened the menu and read nothing; it then switched off.
	Check(Decide({t, UNKNOWN, false, false, true, false}, until) == Action::WAIT && until == t + WAIT_S, "first start after flashing, on the desk: wait");
	Check(Decide({t, UNKNOWN, false, false, true, true}, until) == Action::READ_NOW, "first start after flashing, on the meter: read");
	Check(Decide({t, 0, false, false, true, false}, until) == Action::WAIT && until == t + WAIT_S, "button, meter gone since the last round: wait");
	Check(Decide({t, 0, false, false, true, true}, until) == Action::NONE, "menu only, meter answered last time");
	Check(Decide({t + 900, stored, false, false, true, true}, until) == Action::READ_NOW, "button after plugging in: read now");
	Check(Decide({t + 900, stored, false, false, true, false}, until) == Action::WAIT, "button before plugging in: wait");

	Check(Decide({t - 90000, stored, true, false, false, false}, until) == Action::WAIT && until == t - 90000 + WAIT_S, "the clock went back: at most one wait");

	// 24-12-2026: flashed on USB, the wait ended, USB pulled out and carried to the meter: it was off and saw nothing.
	Check(Decide({t + 900, stored, true, false, false, false, true}, until) == Action::WAIT && until == t + 900 + WAIT_S, "on USB: wait again");
	Check(Decide({t + 900, 0, true, true, false, true, true}, until) == Action::NONE && until == 0, "on USB with a meter that answers: no wait");
	Check(EndInRound(t + 600, t + 300) == t + 295, "the wait goes on in the next round");
	Check(EndInRound(t + 20, t + 300) == t + 230, "the wait ends between two rounds: sleep only just before the next one");
	Check(EndInRound(t + 250, t + 300) == t + 295, "the wait ends just before the round: stay on");

	// 26-12-2026: a meter on a cable of 4 wires (no power) came back during the wait and was not noticed.
	Check(DataFromMeter(700, 0), "a telegram without power on the cable");
	Check(!DataFromMeter(0, 0) && !DataFromMeter(1, 0), "no cable: nothing, or one break");
	Check(DataFromMeter(700, MAX_ROUNDS_WITHOUT_TELEGRAM - 1) && !DataFromMeter(700, MAX_ROUNDS_WITHOUT_TELEGRAM), "noise does not keep starting rounds");

	printf(s_failed ? "%d checks failed\n" : "meter_wait_test: all passed\n", s_failed);
	return s_failed ? 1 : 0;
}
