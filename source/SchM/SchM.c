/*
 * SchM.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Ho Thien Ai <thienaiho95@gmail.com>
 */

#include "Osa.h"
#include "OBLamp.h"
#include "SchM.h"
#include "Osx.h"
#include "Can.h"
#include "CANSPI.h"

/* Constants support for Task50ms */
static const OSA_SemaphoreAttr_t SchM_Semaphore_50msAttr = {
		.name = "Semaphore_50ms"
};

static const OSA_TimerAttr_t SchM_Timer_50msAttr = {
		.name = "Timer_50ms"
};

const OSA_ThreadAttr_t SchM_Task_50msAtt =
{
  .name = "Task_50ms",
  .stack_size = 256 * 4,
  .priority = (OSA_Priority_t)OSA_PRIORITY_NORMAL7,
};

/* Constants support for Task100ms */
static const OSA_SemaphoreAttr_t SchM_Semaphore_100msAttr =
{
		.name = "Semaphore_100ms"
};

static const OSA_TimerAttr_t SchM_Timer_100msAttr =
{
		.name = "Timer_100ms"
};

static const OSA_ThreadAttr_t SchM_Task_100msAtt =
{
  .name = "Task_100ms",
  .stack_size = 256 * 4,
  .priority = (OSA_Priority_t)OSA_PRIORITY_NORMAL,
};

static const OSA_ThreadAttr_t SchM_Task_OBLampAtt =
{
  .name = "Task_OBLamp",
  .stack_size = 128 * 4,
  .priority = (OSA_Priority_t)OSA_PRIORITY_HIGH1,
};

static const OSA_ThreadAttr_t SchM_Task_canRxAtt =
{
  .name = "Task_CanRX",
  .stack_size = 256 * 4,
  .priority = (OSA_Priority_t)OSA_PRIORITY_HIGH,
};

/* Semaphores */
static OSA_SemaphoreId_t SchM_Semaphore_50ms;
static OSA_SemaphoreId_t SchM_Semaphore_100ms;

/* Timers */
static OSA_TimerId_t SchM_Timer_50ms;
static OSA_TimerId_t SchM_Timer_100ms;

/* Tasks */
static OSA_ThreadId_t SchM_Task_50ms;
static OSA_ThreadId_t SchM_Task_100ms;
static OSA_ThreadId_t SchM_Task_OBLamp;
static OSA_ThreadId_t SchM_Task_canRx;

static void SchM_Task_periodic50ms(void *argument)
{
	(void)argument;

	for (;;)
	{
		/* Semaphore wait for SchM_Semaphore_50ms */
		(void)OSA_Semaphore_accquire(SchM_Semaphore_50ms, OSA_MAX_DELAY);

		OSX_Task_50ms();
		//OSX_AppTest_togglePin();

		/* Do not release the semaphore, because the task will acquire it immediately */
	}
}

static void SchM_Timer_50msCallback(void * argument)
{
	(void)OSA_Semaphore_release(SchM_Semaphore_50ms);
}

static void SchM_Task_periodic100ms(void * argument)
{
	(void)argument;

	for (;;)
	{
		/* Semaphore wait for SchM_Semaphore_50ms */
		(void)OSA_Semaphore_accquire(SchM_Semaphore_100ms, OSA_MAX_DELAY);

		OSX_Task_100ms();
		//OSX_AppTest_togglePin();

		/* Do not release the semaphore, because the task will acquire it immediately */
	}
}

static void SchM_Timer_100msCallback(void * argument)
{
	(void)OSA_Semaphore_release(SchM_Semaphore_100ms);
}

void SchM_init(void)
{
	OSX_init();
}

void SchM_Semaphore_create(void)
{
	SchM_Semaphore_50ms = OSA_Semaphore_create(1, 0, &SchM_Semaphore_50msAttr);
	SchM_Semaphore_100ms = OSA_Semaphore_create(1, 0, &SchM_Semaphore_100msAttr);
}

void SchM_Timer_create(void)
{
	SchM_Timer_50ms = OSA_Timer_create(SchM_Timer_50msCallback, OSA_TIMER_PERIODIC, NULL, &SchM_Timer_50msAttr);
	SchM_Timer_100ms = OSA_Timer_create(SchM_Timer_100msCallback, OSA_TIMER_PERIODIC, NULL, &SchM_Timer_100msAttr);
}

void SchM_Timer_start(void)
{
	(void)OSA_Timer_start(SchM_Timer_50ms, OSA_MS_TO_MS(50U));
	(void)OSA_Timer_start(SchM_Timer_100ms, OSA_MS_TO_MS(100U));
}

void SchM_MsgQueue_create(void)
{
	Can_MsgQueue_create();
}

void SchM_Task_create(void)
{
	/* BSW Periodic Tasks */
	SchM_Task_50ms = OSA_Thread_create(SchM_Task_periodic50ms, NULL, &SchM_Task_50msAtt);
	SchM_Task_100ms = OSA_Thread_create(SchM_Task_periodic100ms, NULL, &SchM_Task_100msAtt);

	/* BSW Event Tasks */
	SchM_Task_canRx = OSA_Thread_create(Can_RxMessage_task, NULL, &SchM_Task_canRxAtt);

	/* Application Tasks */
	OBLamp_ctor(&OBLamp_actor);
	SchM_Task_OBLamp = OSA_Thread_create(OBLamp_task, &OBLamp_actor, &SchM_Task_OBLampAtt);
}
