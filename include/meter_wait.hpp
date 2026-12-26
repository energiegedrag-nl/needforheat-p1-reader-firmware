#pragma once

#include <cstddef>
#include <cstdint>

/**
 * How long a CoreInk without a meter stays on after a round, so that it reads the meter within seconds when the cable is
 * plugged in: the P1 cable cannot switch a CoreInk on. Header-only, for test/host/meter_wait_test.cpp.
 */
namespace MeterWait
{
	constexpr int64_t WAIT_S = 10 * 60;
	constexpr int64_t SLEEP_BEFORE_ROUND_S = 70; // enough for the scheduler to really switch off (see P1ChargeWindow)

	// A meter without power on the cable (DSMR 2/3, a cable of 4 wires, some splitters) is noticed by its data.
	constexpr size_t DATA_BYTES = 100;		 // within one step of the wait; a telegram has hundreds, a plug that bounces a few
	constexpr int MAX_ROUNDS_WITHOUT_TELEGRAM = 3; // started by data that was no telegram: noise must not keep starting rounds

	inline bool DataFromMeter(size_t bytes, int roundsWithoutTelegram)
	{
		return bytes >= DATA_BYTES && roundsWithoutTelegram < MAX_ROUNDS_WITHOUT_TELEGRAM;
	}

	// Values of storedUntil that are no time.
	constexpr int64_t UNKNOWN = -1;			  // never stored: the first start with this firmware
	constexpr int64_t ANSWERED = 0;			  // the meter answered last time, and gave power
	constexpr int64_t ANSWERED_NO_POWER = 1; // ... and gave no power (DSMR 2/3): only its data can tell that it is back

	/** What is known at the end of a round. */
	struct Round
	{
		int64_t now;		 // system time (s)
		int64_t storedUntil; // kept over power-offs: one of the values above, else the end of the last wait
		bool readTried;		 // the meter was read in this start (a start by hand opens the menu instead)
		bool telegramOk;	 // ... and it answered
		bool newStartByHand; // first round of a start by the power button, a reset or flashing
		bool meterPower;	 // there is power on the P1 cable now
		bool newStartOnUsb;	 // first round of a start on USB power (the power stayed when the module switched off)
	};

	enum class Action
	{
		NONE,	  // switch off as usual
		READ_NOW, // the meter is back, and this start did not read it yet
		WAIT	  // stay on until `until`, or until there is power or data on the cable
	};

	/**
	 * One wait of WAIT_S when the meter disappears and one after each start by hand, not one after every round: a module
	 * that stays without a meter would empty its battery. On USB a new wait each time: asleep, it is off as soon as USB is
	 * pulled out, and does not see the meter it is carried to (24-12-2026). until: also to store when it differs from storedUntil.
	 */
	inline Action Decide(const Round &round, int64_t &until)
	{
		until = round.storedUntil;
		if (round.telegramOk)
		{
			until = round.meterPower ? ANSWERED : ANSWERED_NO_POWER;
			return Action::NONE;
		}
		if (!round.readTried && (round.storedUntil == ANSWERED_NO_POWER || (round.storedUntil == ANSWERED && round.meterPower)))
			return Action::NONE; // a start by hand for the menu, with nothing wrong with the meter
		if (round.meterPower)
			return round.readTried ? Action::NONE : Action::READ_NOW;
		// The clock went back: do not wait for hours.
		const bool implausible = round.storedUntil > round.now + WAIT_S;
		if (round.storedUntil <= ANSWERED_NO_POWER || round.newStartByHand || round.newStartOnUsb || implausible)
			until = round.now + WAIT_S;
		return round.now < until ? Action::WAIT : Action::NONE;
	}

	/**
	 * When to stop waiting in this round. A wait that ends between two rounds goes on until shortly before the next one:
	 * on USB the module then sleeps, and can be pulled out unnoticed, for a minute instead of minutes.
	 */
	inline int64_t EndInRound(int64_t until, int64_t nextRound)
	{
		if (until >= nextRound - SLEEP_BEFORE_ROUND_S)
			return nextRound - 5;
		return nextRound - SLEEP_BEFORE_ROUND_S;
	}
} // namespace MeterWait
