/*
 * Rte.c
 *
 *  Created on: Oct 4, 2026
 *      Author: Ho Thien Ai
 */

#include "IoHwAb_Button.h"
#include "Rte.h"
#include "Rte_ComCbk.h"
#include "Rte_OBLamp.h"

/* TODO: Implement RX CAN signal */
uint8_t Rte_VehicleTemperature = 0U;

/* Engine Information */
static uint8_t Rte_EngineStatus = 0U; 		/* GOOD, FAULT */
static uint16_t Rte_EngineSpeed = 0U; 		/* RPM */

/* Cluster Light State */
static LampState_t Rte_OBLampState = LAMP_INVALID_STATE;

/**
******************************************************************************
* @Callback            : Rte
******************************************************************************
*/

void Rte_OBLampState_write(LampState_t state)
{
	Rte_OBLampState = state;

	/* Update RTE variable to COM module */
	Com_Signal_send(COM_TX_SIGNAL_OBLAMP_STATE_ID, &Rte_OBLampState);
}

void Rte_EngineStatus_write(uint8_t status)
{
	/* Suspend All Interrupts */
	Rte_EngineStatus = status;
	/* Resume All Interrupts */
}

void Rte_EngineSpeed_write(uint16_t speed)
{
	/* Suspend All Interrupts */
		Rte_EngineSpeed = speed;
	/* Resume All Interrupts */
}

void Rte_EngineStatus_read(uint16_t * pStatus)
{
	*pStatus = Rte_EngineStatus;
}

void Rte_EngineSpeed_read(uint16_t * pSpeed)
{
	*pSpeed = Rte_EngineSpeed;
}

void Rte_Com_EngineStatus_notify(void)
{
	uint8_t status;

	Com_Signal_receive(COM_RX_SIGNAL_ENGINE_STATUS_ID, &status);

	/* Publish latest information to RTE */
	Rte_EngineStatus_write(status);
}

void Rte_Com_EngineSpeed_notify(void)
{
	uint16_t speed;

	Com_Signal_receive(COM_RX_SIGNAL_ENGINE_SPEED_ID, &speed);

	/* Publish latest information to RTE */
	Rte_EngineSpeed_write(speed);
}
