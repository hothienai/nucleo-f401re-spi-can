/*
 * PduR.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Ho Thien Ai
 */

#include "PduR.h"
#include "Com_Cbk.h"
#include "Can.h"
#include "PduR_Cfg.h"
#include "Std_Types.h"
#include "Util.h"

const PduInfo_st PduR_Default_PduInfo = {
		NULL,
		0U
};

PduInfo_st PduR_RxPdu_EngineInfo;
PduInfo_st PduR_TxPdu_OBLamp;

void PduR_Init(void)
{
	PduR_TxPdu_OBLamp = PduR_Default_PduInfo;
}

void PduR_CanRx_notify(Can_RxPduId canRxPduId, PduInfo_st * pduInfoPtr)
{
	/* Todo: Implement Routing algorithm */
	uint8_t targetRxModuleId = PduR_CanRxRoutingTable[canRxPduId].targetRxModuleId;
	RxPduId targetRxPduId =  PduR_CanRxRoutingTable[canRxPduId].targetRxPduId;

	switch(targetRxModuleId)
	{
		case PDUR_MODULE_COM_ID:
		{
			Com_Rx_notify(targetRxPduId, pduInfoPtr);
			break;
		}
		case PDUR_MODULE_DCM_ID:
		{
			//Dcm_RxIndication( targetPduId, pduInfoPtr );
			break;
		}
		default:
			break;
	}
}

void PduR_Com_transmit(TxPduId comTxPduId, const PduInfo_st * pduInfoPtr)
{
	uint8_t targetTxModuleId = PduR_ComTxRoutingTable[comTxPduId].targetTxModuleId;
	Can_TxPduId targetTxPduId =  PduR_ComTxRoutingTable[comTxPduId].targetTxPduId;

	switch(targetTxModuleId)
	{
		case PDUR_MODULE_CAN_ID:
		{
			Can_transmit(targetTxPduId, pduInfoPtr);
			break;
		}
		case PDUR_MODULE_CANTP_ID:
		{
			//CanTp_Transmit(targetTxPduId, pduInfoPtr);
			break;
		}
		case PDUR_MODULE_LIN_ID:
		{
			break;
		}
		default:
			break;
	}
}
