/*
 * ComStack_Types.h
 *
 *  Created on: Oct 18, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __COMSTACK_TYPES_H__
#define __COMSTACK_TYPES_H__

#include <stdint.h>

typedef struct {
	uint8_t * PduDataPtr;
	uint8_t PduLen;
} PduInfo_st;

typedef enum {
	COM_TX_PDU_CLUSTERINFO_ID = 0x00U,
	DCM_TX_PDU_DIAG_INFORRES_ID,

	COM_TX_PDU_INVALID_ID = 0xFFU
} TxPduId;

typedef enum {
	COM_RX_PDU_ENGINEINFO_ID = 0x00U,
	DCM_RX_PDU_DIAG_INFOREQ_ID,

	COM_RX_PDU_INVALID_ID = 0xFFU
} RxPduId;

typedef enum {
	CAN_TX_PDU_OBLAMP_ID = 0x00U,
	CAN_TX_PDU_DIAG_INFORES_ID,

	CAN_TX_PDU_INVALID_ID = 0xFFU
} Can_TxPduId;

typedef enum {
	CAN_RX_PDU_ENGINEINFO_ID = 0x00U,
	CAN_RX_PDU_DIAG_INFOREQ_ID,

	CAN_RX_PDU_INVALID_ID = 0xFFU
} Can_RxPduId;

#endif /* __COMSTACK_TYPES_H__ */
