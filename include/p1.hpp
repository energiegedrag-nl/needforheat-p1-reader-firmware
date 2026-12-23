#pragma once

void readP1Task(void *taskInfo);

#ifdef NFH_BOARD_P1BASE_V3
#include <ctime>

/** Without a meter wait for it a while, else charge from the P1 port until shortly before nextRound; true: a round has to start now (see Scheduler::SetBeforePowerOff). */
bool P1ChargeWindow(time_t nextRound);

/** Before Scheduler::Start(): switched on by hand on a meter, after a time without it or switched off: read it at once. */
void P1ReadAtStart();
#endif

