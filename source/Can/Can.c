/*
 * Can.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Ho Thien Ai
 */

#include "Std_Types.h"
#include "ComStack_Types.h"
#include "Can.h"
#include "Can_Cfg.h"
#include "PduR_Cbk.h"
#include "ExtCanDrv.h"
#include "Util.h"

#define CAN_RX_MESSAGE_QUEUE_SIZE		( 5U )

/* CAN RX Message Queue */
OSA_EventQueueId_t Can_RxMessage_queue;

/* Todo: Implement TX/RX CAN PDU Queue Buffers */

const CanPdu_st Can_DefRx_pdu =
{
		0x7FF,
		8,
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }
};

const CanPdu_st Can_DefTx_OBLamp_pdu =
{
		CAN_TX_PDU_OBLAMP_ID,
		8,
		{ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }
};

/* Current approach: One CAN PDU mailbox for receiving */
CanPdu_st Can_RxPdu_mailbox;

CanPdu_st Can_TxPdu_OBLamp;

/* Engine Control related IDs: 0x200 to 0x3FF */

/* Body Control related IDs: 0x300 - 0x5FF */

/* Infotainment related IDs: 0x600 - 0x6FF */

/* Diagnostics related IDs: 0x700 - 0x7FF */

static void Can_TxPdu_OBLamp_transmit(void)
{
	CanPdu_st * pTxPdu = &Can_TxPdu_OBLamp;
	uCAN_MSG * pTxMessage = ExtCanDrv_TxMailBox_get();

	if ((pTxPdu->Id > 0x000U) && (pTxPdu->Id < 0x7FFU))
	{
		/* Copy CAN PDU information to CAN message mailbox */
		pTxMessage->frame.id = pTxPdu->Id;
		pTxMessage->frame.dlc = pTxPdu->Dlc;
		Util_Mem_copy(&(pTxPdu->Sdu[0]), &(pTxMessage->frame.data0), pTxPdu->Dlc);

		ExtCanDrv_transmit(pTxMessage);
		ExtCanDrv_TxMailBox_clear();
	}
	else
	{
		/* In valid message, do nothing */
	}
}

static void Can_RxMessage_handle(uCAN_MSG * pRxMsg)
{
	CanPdu_st * pRxPdu = NULL;
	PduInfo_st pduInfo = {NULL, 0U};

	if ((pRxMsg->frame.id > 0x000U) && (pRxMsg->frame.id < 0x7FFU))
	{
		pRxPdu = &Can_RxPdu_mailbox;

		/* Copy CAN message to CAN RX PDU Mailbox */
		pRxPdu->Id = pRxMsg->frame.id;
		pRxPdu->Dlc = pRxMsg->frame.dlc;
		Util_Mem_copy(&pRxMsg->frame.data0, pRxPdu->Sdu, pRxMsg->frame.dlc);

		/* Clear after copied! */
		ExtCanDrv_RxMailBox_clear();

		/* Update PDU information */
		pduInfo.PduDataPtr = pRxPdu->Sdu;
		pduInfo.PduLen = pRxPdu->Dlc;

		switch(pRxPdu->Id)
		{
			case CAN_RXMSG_ENGINEINFO_ID:
			{
				PduR_CanRx_notify(CAN_RX_PDU_ENGINEINFO_ID, &pduInfo);
				break;
			}
			default:
				break;
		}
	}
	else
	{
		/* Invalid message ID, do nothing */
	}
}


void Can_init(void)
{
	Can_RxPdu_mailbox = Can_DefRx_pdu;
	Can_TxPdu_OBLamp = Can_DefTx_OBLamp_pdu;
}

void Can_MsgQueue_create(void)
{
	/* Create RX message queue */
	Can_RxMessage_queue = OSA_MessageQueue_create(CAN_RX_MESSAGE_QUEUE_SIZE, sizeof(uCAN_MSG), NULL);
}

/* Reserve for other implementation approach */
void Can_RxIndication(uCAN_MSG * pRxMessage)
{
}

/* This API is just update the CAN PDU information, not actual transmission to CAN */
void Can_transmit(TxPduId txPduId, const PduInfo_st * pduInfoPtr)
{
	CanPdu_st * pTxPdu = NULL;

	switch(txPduId)
	{
		case CAN_TX_PDU_OBLAMP_ID:
		{
			/* Copy data from PDUR to CAN */
			pTxPdu = &Can_TxPdu_OBLamp;
			pTxPdu->Id = CAN_TXMSG_OBLAMP_ID;
			pTxPdu->Dlc = pduInfoPtr->PduLen;
			Util_Mem_copy(pduInfoPtr->PduDataPtr, pTxPdu->Sdu, pduInfoPtr->PduLen);
			break;
		}
		default:
			break;
	}
}

/* Reserve for polling implementation */
void Can_MainFunction_Rx(void)
{
	uint8_t evt = ExtCanDrv_RxMsgEvent_get();
	if (evt != 0U)
	{
		uCAN_MSG * pRxMessage = ExtCanDrv_RxMailBox_get();
		Can_RxMessage_handle(pRxMessage);
		ExtCanDrv_RxMsgEvent_clear();
	}
	else
	{
		/* Do nothing */
	}


}

void Can_RxMessage_task(void * argument)
{
	uCAN_MSG rxMessage;

	(void)argument;

	for (;;)
	{
		/* Only handle the message when one was actually received */
		(void)OSA_Message_get(Can_RxMessage_queue, &rxMessage, NULL, OSA_MAX_DELAY);
		Can_RxMessage_handle(&rxMessage);
	}
}

void Can_MainFunction_Tx(void)
{
	Can_TxPdu_OBLamp_transmit();
}

void Can_RxMessage_notify(void)
{

}

void Can_RxMessage_post(uCAN_MSG * pRxMessage)
{
	( void )OSA_Message_post(Can_RxMessage_queue, pRxMessage, 0U, 0U);
}
