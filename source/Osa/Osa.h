/*
 * Osa.h
 *
 *  Created on: Nov 11, 2026
 *      Author: Ho Thien Ai <thienaiho95@gmail.com>
 */

#ifndef __OSA_H__
#define __OSA_H__

#include "cmsis_os2.h"
#include "freeRTOS.h"

typedef osPriority_t			OSA_Priority_t;

#define OSA_PRIORITY_HIGH		(osPriorityHigh)
#define OSA_PRIORITY_HIGH1		(osPriorityHigh1)
#define OSA_PRIORITY_NORMAL7	(osPriorityNormal7)
#define OSA_PRIORITY_NORMAL		(osPriorityNormal)

#define OSA_MS_TO_MS			pdMS_TO_TICKS
#define OSA_MAX_DELAY			portMAX_DELAY

#define OSA_TIMER_PERIODIC		(osTimerPeriodic)
#define OSA_TIMER_ONESHOT		(osTimerOnce)

typedef osMessageQueueId_t 		OSA_EventQueueId_t;

typedef osEventFlagsId_t		OSA_EventFlagId_t;

typedef osThreadAttr_t			OSA_ThreadAttr_t;
typedef osThreadId_t			OSA_ThreadId_t;

typedef osSemaphoreAttr_t		OSA_SemaphoreAttr_t;
typedef osSemaphoreId_t			OSA_SemaphoreId_t;

typedef osTimerAttr_t			OSA_TimerAttr_t;
typedef osTimerId_t				OSA_TimerId_t;

#define OSA_EventFlags_get		osEventFlagsGet
#define OSA_EventFlags_clear	osEventFlagsClear
#define OSA_EventFlags_wait		osEventFlagsWait

#define OSA_EventQueue_create	osMessageQueueNew
#define OSA_Event_post			osMessageQueuePut
#define OSA_Event_get			osMessageQueueGet

#define OSA_MessageQueue_create	osMessageQueueNew
#define OSA_Message_post		osMessageQueuePut
#define OSA_Message_get			osMessageQueueGet

#define OSA_Thread_create		osThreadNew

#define OSA_delay				osDelay

#define OSA_Thread_yield		osThreadYield

#define OSA_Semaphore_create	osSemaphoreNew
#define OSA_Semaphore_accquire	osSemaphoreAcquire
#define OSA_Semaphore_release	osSemaphoreRelease

#define OSA_Timer_create		osTimerNew
#define OSA_Timer_start			osTimerStart

#endif /* __OSA_H__ */
