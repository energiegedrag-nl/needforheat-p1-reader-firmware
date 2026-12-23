#pragma once

#include <cstdint>

/**
 * How long a CoreInk without a meter stays on after a round, so that it reads the meter within seconds when the cable is
 * plugged in: power on the P1 cable cannot switch a CoreInk on. Header-only, for test/host/meter_wait_test.cpp.
 */
namespace MeterWait
{
	constexpr int64_t WAIT_S = 10 * 60;

	/** What is known at the end of a round. */
	struct Round
	{
		int64_t now;		 // system time (s)
		int64_t storedUntil; // kept over power-offs: 0 while the meter answers, else the end of the last wait
		bool readTried;		 // the meter was read in this start (a start by hand opens the menu instead)
		bool telegramOk;	 // ... and it answered
		bool newStartByHand; // first round of a start by the power button, a reset or flashing
		bool meterPower;	 // there is power on the P1 cable now
	};

	enum class Action
	{
		NONE,	  // switch off as usual
		READ_NOW, // the meter is back, and this start did not read it yet
		WAIT	  // stay on until `until`, or until there is power on the cable
	};

	/**
	 * One wait of WAIT_S when the meter disappears and one after each start by hand, not one after every round: a module
	 * that stays without a meter would empty its battery. until: also to store when it differs from storedUntil.
	 */
	inline Action Decide(const Round &round, int64_t &until)
	{
		until = round.storedUntil;
		if (round.telegramOk)
		{
			until = 0;
			return Action::NONE;
		}
		if (!round.readTried && round.storedUntil == 0)
			return Action::NONE; // only the menu, and the meter answered last time
		if (round.meterPower)
			return round.readTried ? Action::NONE : Action::READ_NOW;
		// The clock went back: do not wait for hours.
		const bool implausible = round.storedUntil > round.now + WAIT_S;
		if (round.storedUntil == 0 || round.newStartByHand || implausible)
			until = round.now + WAIT_S;
		return round.now < until ? Action::WAIT : Action::NONE;
	}
} // namespace MeterWait
