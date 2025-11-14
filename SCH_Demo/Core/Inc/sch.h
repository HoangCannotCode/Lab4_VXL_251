/*
 * sch.h
 *
 *  Created on: Oct 31, 2025
 *      Author: nguye
 */

#ifndef INC_SCH_H_
#define INC_SCH_H_
#include "main.h"

volatile uint32_t g_current_ticks;

typedef struct {
	void (*pT) (void);
	//uint32_t delay;
	uint32_t period;
	uint32_t absoluteTick;
	//uint8_t runFlag;
	uint32_t taskID;
} sTask;

#define SCH_MAX_TASKS 5
#define NO_TASK_ID 0

void SCH_Init(void);
void SCH_Update(void);
unsigned char SCH_Add_Task (void (*pFunction) (),
							unsigned int DELAY,
							unsigned PERIOD);
void SCH_Dispatch_Tasks(void);
unsigned char SCH_Delete_Task(const uint32_t TASK_INDEX);
//void SCH_Sleep();
//void SCH_Report_Status(void);

#endif /* INC_SCH_H_ */
