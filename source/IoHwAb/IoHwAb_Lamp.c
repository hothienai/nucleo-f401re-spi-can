/*
 * IoHwAb_Lgt.c
 *
 *  Created on: Oct 13, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#include "stm32f4xx_hal.h"
#include "IoHwAb_Lamp.h"

static LampState_t IoHwAb_Lamp_getState(IoHwAb_LampId_et id)
{
	LampState_t state = LAMP_INVALID_STATE;

	switch (id)
	{
		case IOHWAB_OBLAMP_ID:
			state = (LampState_t)HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5);
			break;
		case IOHWAB_LAMP_MAX_ID:
		case IOHWAB_LAMP_INVALID_ID:
		default:
			break;
	}

	return state;
}

static void IoHwAb_Lamp_setState(IoHwAb_LampId_et id, LampState_t state)
{
	switch (id)
	{
		case IOHWAB_OBLAMP_ID:
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (GPIO_PinState)state);
			break;
		case IOHWAB_LAMP_MAX_ID:
		case IOHWAB_LAMP_INVALID_ID:
		default:
			break;
	}
}

static void IoHwAb_Lamp_toggleState(IoHwAb_LampId_et id)
{
	switch (id)
	{
		case IOHWAB_OBLAMP_ID:
			HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
			break;
		case IOHWAB_LAMP_MAX_ID:
		case IOHWAB_LAMP_INVALID_ID:
		default:
			break;
	}
}

void IoHwAb_init(void)
{
	/* OBLamp init */
	IoHwAb_Lamp_setState(IOHWAB_OBLAMP_ID, LAMP_OFF_STATE);
}

void IoHwAb_OBLamp_getState(LampState_t * pState)
{
	*pState = IoHwAb_Lamp_getState(IOHWAB_OBLAMP_ID);
}

void IoHwAb_OBLamp_setState(LampState_t state)
{
	IoHwAb_Lamp_setState(IOHWAB_OBLAMP_ID, state);
}

void IoHwAb_OBLamp_toggleState( void )
{
	IoHwAb_Lamp_toggleState(IOHWAB_OBLAMP_ID);
}
