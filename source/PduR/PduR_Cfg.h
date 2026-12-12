/*
 * PduR_Cfg.h
 *
 *  Created on: Oct 20, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __PDUR_CFG_H__
#define __PDUR_CFG_H__

#include <stdint.h>
#include "ComStack_Types.h"

/* The IDs defined in AUTOSAR Spec? */
#define PDUR_MODULE_COM_ID		( ( uint8_t ) 0x32U )
#define PDUR_MODULE_DCM_ID		( ( uint8_t ) 0x13U )
#define PDUR_MODULE_CAN_ID		( ( uint8_t ) 0x50U )
#define PDUR_MODULE_CANTP_ID	( ( uint8_t ) 0x23U )
#define PDUR_MODULE_LIN_ID		( ( uint8_t ) 0x52U )

typedef struct {
	uint8_t targetTxModuleId;
	Can_TxPduId targetTxPduId;
} PduR_TxRoutingPath;

typedef struct {
	uint8_t targetRxModuleId;
	RxPduId targetRxPduId;
} PduR_RxRoutingPath;


extern const PduR_TxRoutingPath PduR_ComTxRoutingTable[];
extern const PduR_RxRoutingPath PduR_CanRxRoutingTable[];

#endif /* __PDUR_CFG_H__ */
