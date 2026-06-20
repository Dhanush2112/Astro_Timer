/* Scheduler.h
 * Scheduling and program execution
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "HAL_GPIO/HAL_GPIO.h"

void Scheduler_Init(void);
void Scheduler_RunMinuteTick(void);
void Scheduler_RunFiveSecondTick(void);

#endif /* SCHEDULER_H */
