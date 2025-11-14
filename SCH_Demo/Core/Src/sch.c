/*
 * sch.c
 *
 *  Created on: Oct 31, 2025
 *      Author: nguye
 */

#include "sch.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];

void SCH_Init(void) {
	unsigned char i;
	g_current_ticks = 0;
	for(i = 0; i < SCH_MAX_TASKS; i++) {
		SCH_Delete_Task(i);
	}
}

unsigned char SCH_Add_Task (void (*pFunction) (), unsigned int DELAY, unsigned PERIOD) {
	unsigned char Index = 0;

	while ((SCH_tasks_G[Index].pT != 0) && (Index < SCH_MAX_TASKS)) {
	        Index++;
	}

	if (Index == SCH_MAX_TASKS) {
		return SCH_MAX_TASKS;
	}

	SCH_tasks_G[Index].pT = pFunction;
	SCH_tasks_G[Index].period = PERIOD;

	SCH_tasks_G[Index].absoluteTick = g_current_ticks + DELAY;

	return Index;
}

void SCH_Update(void) {
    g_current_ticks++;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
	if (taskID >= SCH_MAX_TASKS) {
		return 0; //Failed
	}

	SCH_tasks_G[taskID].pT = 0;
	SCH_tasks_G[taskID].period = 0;
	SCH_tasks_G[taskID].absoluteTick = 0;

	return 1; //Completed
}

void SCH_Dispatch_Tasks(void) {
	unsigned char Index;

	for (Index = 0; Index < SCH_MAX_TASKS; Index++) {
		if (SCH_tasks_G[Index].pT) {
			if (g_current_ticks >= SCH_tasks_G[Index].absoluteTick) { // Can it run?
				(*SCH_tasks_G[Index].pT)(); //Running

				if (SCH_tasks_G[Index].period == 0) { //This is one-time function
					SCH_Delete_Task(Index);
				} else { //This is periodic function
					SCH_tasks_G[Index].absoluteTick += SCH_tasks_G[Index].period;
				}
			}
		}
	}
}
