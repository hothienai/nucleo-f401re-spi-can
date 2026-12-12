/*
 * ComSig.h
 *
 *  Created on: Oct 4, 2026
 *      Author: Ho Thien Ai
 */

#ifndef __COM_H__
#define __COM_H__

#include "Rte_ComCbk.h"
#include "PduR.h"

typedef enum {
	COM_RX_SIGNAL_ENGINE_STATUS_ID = 0x0000U,
	COM_RX_SIGNAL_ENGINE_SPEED_ID,
	COM_TX_SIGNAL_OBLAMP_STATE_ID,
	/* Add new signal here */
	COM_RX_SIGNAL_INVALID_ID = 0xFFFFU
} ComSignalId_et;

typedef union {
	struct {
		uint8_t status_u8;
		uint8_t Reserved_u8;
		uint16_t speed_u16;
		uint32_t Reserved_u32;
	};
	uint8_t Payload[8];
} Com_EngineInfo_Sdu_ut;

typedef union {
	struct {
		uint8_t Temperature_u8;
		uint8_t Reserved_u8;
		uint16_t Reserved_u16;
		uint32_t Reserved_u32;
	};
	uint8_t Payload[8];
} Com_VehicleInfor_Sdu_ut;

typedef union {
	struct {
		uint8_t state_u8;
		uint8_t Reserved_u8;
		uint16_t Reserved_u16;
		uint32_t Reserved_u32;
	};
	uint8_t Payload[8];
} Com_OBLamp_Sdu_ut;

void Com_init( void );
void Com_Signal_send(ComSignalId_et signalId, void * signalDataPtr);
void Com_Signal_receive(ComSignalId_et signalId, void * signalDataPtr);
void Com_MainFunction_Rx(void);
void Com_MainFunction_Tx(void);

#endif /* __COM_H__ */
