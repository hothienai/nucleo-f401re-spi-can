/*
 * OBLamp.c
 *
 *  Created on: Oct 15, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#include "OBLamp.h"
#include "Rte_OBLamp.h"
#include "Rte.h"

#define OBLAMP_TASK_NAME			"OBLamp_Task"
#define OBLAMP_TASK_STACKDEPTH		(512U)
#define OBLAMP_EVTQUEUE_SIZE		(5U)
#define OBLAMP_TIMEOUT_MS			(500U)
#define OBLAMP_BLINKCOUNT			(10U)

OSA_EventQueueId_t OBLamp_evtQueue;
OBLamp OBLamp_actor;

static void OBLamp_statemachine(OBLamp * const me, Event const * const e)
{
	switch (me->state)
	{
		case OFF_STATE:
		{
			switch (e->sig)
			{
				case OBLAMP_ENTRY_SIG:
				{
					Rte_Call_OBLamp_turnOff();
					Rte_OBLampState_write(LAMP_OFF_STATE);
					break;
				}
				case OBLAMP_BUTTON_PRESSED_SIG:
				{
					/* State transition happened */
					me->state = ON_STATE;
					Event evt = {OBLAMP_ENTRY_SIG};
					OBLamp_post(&evt);
					break;
				}
				default:
					break;
			}
			break;
		}
		case ON_STATE:
		{
			switch (e->sig)
			{
				case OBLAMP_ENTRY_SIG:
				{
					Rte_Call_OBLamp_turnOn();
					Rte_OBLampState_write(LAMP_ON_STATE);
					break;
				}
				case OBLAMP_BUTTON_PRESSED_SIG:
				{
					uint16_t speed = 0U;
					Rte_EngineSpeed_read(&speed);

					if (0x07FF > speed)
					{
						me->timeout = 2U * OBLAMP_TIMEOUT_MS;
					}
					else
					{
						me->timeout = OBLAMP_TIMEOUT_MS / 2U;
					}
					me->blinkCtr = OBLAMP_BLINKCOUNT;

					/* State transition happened */
					me->state = BLINK_STATE;
					Event evt = {OBLAMP_ENTRY_SIG};
					OBLamp_post(&evt);
					break;
				}
				default:
					break;
			}
			break;
		}
		case BLINK_STATE:
		{
			switch (e->sig)
			{
				case OBLAMP_ENTRY_SIG:
				{
					Rte_Call_OBLamp_turnOn();
					Rte_OBLampState_write(LAMP_ON_STATE);

					/* Blocking delay, task blocked */
					OSA_delay(OSA_MS_TO_MS(me->timeout));

					/* Delay finished, post event */
					Event evt = {OBLAMP_TIMEOUT_SIG};
					OBLamp_post(&evt);
					break;
				}
				case OBLAMP_TIMEOUT_SIG:
				{
					--me->blinkCtr;

					/* State transition happened */
					me->state = PAUSE_STATE;
					Event evt = {OBLAMP_ENTRY_SIG};
					OBLamp_post(&evt);
					break;
				}
				default:
					break;
			}
			break;
		}
		case PAUSE_STATE:
		{
			switch (e->sig)
			{
				case OBLAMP_ENTRY_SIG:
				{
					Rte_Call_OBLamp_turnOff();
					Rte_OBLampState_write(LAMP_OFF_STATE);

					/* Blocking delay, task blocked */
					OSA_delay(OSA_MS_TO_MS(me->timeout));

					/* Delay finished, post event */
					Event evt = {OBLAMP_TIMEOUT_SIG};
					OBLamp_post(&evt);
					break;
				}
				case OBLAMP_TIMEOUT_SIG:
				{
					--me->blinkCtr;

					if (me->blinkCtr > 0U)
					{
						me->state = BLINK_STATE;
					}
					else
					{
						me->state = OFF_STATE;
					}

					/* State transition happened */
					Event evt = {OBLAMP_ENTRY_SIG};
					OBLamp_post(&evt);
					break;
				}
				default:
					break;
			}
			break;
		}
		default:
			break;
	}
}

void OBLamp_ctor(OBLamp * const me)
{
	me->state = OFF_STATE;
	me->timeout = 0U;
	me->blinkCtr = 0U;
}

void OBLamp_task(void * argument)
{
	OBLamp * me = (OBLamp *)argument;
	OBLamp_evtQueue = OSA_EventQueue_create(OBLAMP_EVTQUEUE_SIZE, sizeof(Event), NULL);
	Event evt = {OBLAMP_ENTRY_SIG};

	/* Post first event */
	OBLamp_post(&evt);

	for(;;)
	{
		Event * e = &evt;

		/* Wait for events */
		(void)OSA_Event_get(OBLamp_evtQueue, e, NULL, OSA_MAX_DELAY);
		OBLamp_statemachine(me, e);
	}
}

void OBLamp_post(Event const * const e)
{
	OSA_Event_post(OBLamp_evtQueue, (void *)e, 0U, 0U);
}
