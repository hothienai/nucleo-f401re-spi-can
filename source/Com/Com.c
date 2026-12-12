/*
 * ComSig.c
 *
 *  Created on: Oct 4, 2026
 *      Author: Ho Thien Ai
 */

#include <stddef.h>
#include "Com.h"
#include "Util.h"
#include "Std_Types.h"

/* Engine Control related IDs: 0x200 to 0x3FF */

/* Body Control related IDs: 0x300 - 0x5FF */

/* Infotainment related IDs: 0x600 - 0x6FF */

/* Diagnostics related IDs: 0x700 - 0x7FF */

const Com_EngineInfo_Sdu_ut Com_DefRxSdu_EngineInfo =
{
		{
			0x00, 0x00, 0x0000, 0x0000000
		}
};

const Com_OBLamp_Sdu_ut Com_DefTxSdu_OBLamp =
{
		{
			0x00, 0x00, 0x0000, 0x0000000
		}
};

static Com_EngineInfo_Sdu_ut Com_RxSdu_EngineInfo;
static Com_OBLamp_Sdu_ut Com_TxSdu_OBLamp;

static void Com_RxSdu_EngineInfo_receive(void)
{
	Rte_Com_EngineStatus_notify();
	Rte_Com_EngineSpeed_notify();
}

static void Com_TxSdu_OBLamp_transmit(void)
{
	Com_OBLamp_Sdu_ut * pTxComSdu = &Com_TxSdu_OBLamp;
	PduInfo_st pduInfo =
	{
			NULL,
			0U
	};

	pduInfo.PduLen = sizeof(Com_OBLamp_Sdu_ut);
	pduInfo.PduDataPtr = pTxComSdu->Payload;

	PduR_Com_transmit(COM_TX_PDU_CLUSTERINFO_ID, &pduInfo);
}

void Com_init(void)
{
	Com_RxSdu_EngineInfo = Com_DefRxSdu_EngineInfo;
	Com_TxSdu_OBLamp = Com_DefTxSdu_OBLamp;
}

void Com_Signal_send(ComSignalId_et signalId, void * signalDataPtr)
{
	switch(signalId)
	{
		case COM_TX_SIGNAL_OBLAMP_STATE_ID:
		{
			const uint8_t * const srcDataPtr = (const uint8_t *)signalDataPtr;
			uint8_t * destDataPtr = &Com_TxSdu_OBLamp.state_u8;
			*destDataPtr = *srcDataPtr;

			break;
		}
		default:
			/* Invalid signal ID, ignore it */
			break;
	}
}

void Com_Signal_receive(ComSignalId_et signalId, void * signalDataPtr)
{
	switch(signalId)
	{
		case COM_RX_SIGNAL_ENGINE_STATUS_ID:
		{
			const uint8_t * const srcDataPtr = &Com_RxSdu_EngineInfo.status_u8;
			uint8_t * destDataPtr = (uint8_t *)signalDataPtr;

			*destDataPtr = *srcDataPtr;

			break;
		}
		case COM_RX_SIGNAL_ENGINE_SPEED_ID:
		{
			const uint16_t * const srcDataPtr = &Com_RxSdu_EngineInfo.speed_u16;
			uint16_t * destDataPtr = (uint16_t *)signalDataPtr;

			*destDataPtr = *srcDataPtr;

			break;
		}
		default:
			/* Invalid signal ID, ignore it */
			break;
	}
}

void Com_Rx_notify(RxPduId rxPduId, const PduInfo_st * pduInfoPtr)
{
	uint8_t * comRxSduPtr = NULL;

	switch( rxPduId )
	{
		case COM_RX_PDU_ENGINEINFO_ID:
		{
			/* Copy data from PDUR to COM */
			comRxSduPtr = (uint8_t *)&Com_RxSdu_EngineInfo;
			Util_Mem_copy(pduInfoPtr->PduDataPtr, comRxSduPtr, pduInfoPtr->PduLen);

			/*Post processing for Endianness mismatching: CAN transmits MSB first (Big-Endian), ST microcontroller is Little-Endian   */
			Com_RxSdu_EngineInfo.speed_u16 = Util_U16_Endian_revert(Com_RxSdu_EngineInfo.speed_u16);

			/* Push the signals to RTE */
			Com_RxSdu_EngineInfo_receive();
			break;
		}
		default:
			break;
	}
}

/* Option for COM RX polling implementation */
void Com_MainFunction_Rx(void)
{
	Com_RxSdu_EngineInfo_receive();
}

void Com_MainFunction_Tx(void)
{
	Com_TxSdu_OBLamp_transmit();
}
