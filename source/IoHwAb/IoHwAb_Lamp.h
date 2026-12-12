/*
 * IoHwAb_Lgt.h
 *
 *  Created on: Oct 13, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __IOHWAB_LAMP_H__
#define __IOHWAB_LAMP_H__

#include <stdint.h>
#include "Lamp_Types.h"

typedef enum {
	IOHWAB_OBLAMP_ID = 0x00U,
	IOHWAB_LAMP_MAX_ID,
	IOHWAB_LAMP_INVALID_ID = 0xFFU
} IoHwAb_LampId_et;

void IoHwAb_init(void);
void IoHwAb_OBLamp_getState (LampState_t * pState);
void IoHwAb_OBLamp_setState(LampState_t state);
void IoHwAb_OBLamp_toggleState(void);

#endif /* __IOHWAB_LAMP_H__ */
