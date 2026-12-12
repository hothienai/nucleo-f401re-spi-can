/*
 * OBLamp.h
 *
 *  Created on: Oct 15, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __OBLAMP_H__
#define __OBLAMP_H__

#include "OSA.h"

typedef enum
{
	OFF_STATE,
	ON_STATE,
	BLINK_STATE,
	PAUSE_STATE
} State;

typedef struct
{
	State state;
	uint16_t timeout;
	uint16_t blinkCtr;
} OBLamp;

enum EventSignals
{
	OBLAMP_ENTRY_SIG,
	OBLAMP_BUTTON_PRESSED_SIG,
	OBLAMP_TIMEOUT_SIG
};

typedef uint16_t Signal;

typedef struct {
	Signal sig;
} Event;

extern OSA_EventQueueId_t OBLamp_evtQueue;
extern OBLamp OBLamp_actor;

void OBLamp_ctor(OBLamp * const me);
void OBLamp_task( void * argument );
void OBLamp_post(Event const * const e);

#endif /* __OBLAMP_H__ */
