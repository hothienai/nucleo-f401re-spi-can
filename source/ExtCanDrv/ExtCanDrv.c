/*
 * ExtCanDriver.c
 *
 *  Created on: Oct 10, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#include "ExtCanDrv.h"
#include "CANSPI.h"
#include "MCP2515.h"
#include "Can_Cbk.h"

const uCAN_MSG ExtCanDrv_DefRx_msg = {
		{
			dSTANDARD_CAN_MSG_ID_2_0B,
			0x7FFU,
			8,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
		}
};

const uCAN_MSG ExtCanDrv_DefTx_msg = {
		{
			dSTANDARD_CAN_MSG_ID_2_0B,
			0x7FFU,
			8,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
		}
};

uCAN_MSG ExtCanDrv_RxMsg_mailbox;
uCAN_MSG ExtCanDrv_TxMsg_mailbox;

static uint8_t ExCanDrv_RxMsg_event;

void ExtCanDrv_init( void )
{
	CANSPI_Initialize();
	ExtCanDrv_RxMsg_mailbox = ExtCanDrv_DefRx_msg;
	ExtCanDrv_TxMsg_mailbox = ExtCanDrv_DefTx_msg;
	ExCanDrv_RxMsg_event = 0U;
}

void ExtCanDrv_notify(void)
{
	// 1. Read the MCP2515 Interrupt Flag Register over SPI
	CANINTF CANINTF_Reg;
	uCAN_MSG rxMsg;

	CANINTF_Reg.Reg = MCP2515_ReadByte(MCP2515_CANINTF);

	// 2. Check if RX Buffer 0 has an unread message
	if ( CANINTF_Reg.RX0IF != 0 )
	{
		CANSPI_Receive(&rxMsg);              // Read payload via SPI
		MCP2515_BitModify(MCP2515_CANINTF, CANINTF_RX0IF, 0x00); 	// Clear flag to release INT pin

		Can_RxMessage_post(&rxMsg);
	}
	else
	{
		/* Do nothing */
	}

	// 3. Check if RX Buffer 1 has an unread message
	if (CANINTF_Reg.RX1IF != 0)
	{
		CANSPI_Receive(&rxMsg);				// Read payload via SPI
		MCP2515_BitModify(MCP2515_CANINTF, CANINTF_RX1IF, 0x00); 	// Clear flag to release INT pin

		Can_RxMessage_post(&rxMsg);
	}
	else
	{
		/* Do nothing */
	}
}

uint8_t ExtCanDrv_RxMsgEvent_get(void)
{
	return ExCanDrv_RxMsg_event;
}

void ExtCanDrv_RxMsgEvent_clear(void)
{
	ExCanDrv_RxMsg_event = 0U;
}

uCAN_MSG * ExtCanDrv_RxMailBox_get(void)
{
	return &ExtCanDrv_RxMsg_mailbox;
}

uCAN_MSG * ExtCanDrv_TxMailBox_get(void)
{
	return &ExtCanDrv_TxMsg_mailbox;
}

void ExtCanDrv_RxMailBox_clear(void)
{
	ExtCanDrv_RxMsg_mailbox = ExtCanDrv_DefRx_msg;
}

void ExtCanDrv_TxMailBox_clear(void)
{
	ExtCanDrv_TxMsg_mailbox = ExtCanDrv_DefTx_msg;
}

void ExtCanDrv_transmit(uCAN_MSG * pMsg)
{
	CANSPI_Transmit(pMsg);
}
