/*
 * PduR_Cfg.c
 *
 *  Created on: Oct 20, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#include <stdint.h>
#include "PduR_Cfg.h"
#include "Com_Cfg.h"
#include "Can_Cfg.h"

const PduR_TxRoutingPath PduR_ComTxRoutingTable[] = {
		/* COM_TX_PDU_CLUSTERINFO_ID */
		[0] = {
				.targetTxModuleId = PDUR_MODULE_CAN_ID,
				.targetTxPduId = CAN_TX_PDU_OBLAMP_ID
		}
};

const PduR_RxRoutingPath PduR_CanRxRoutingTable[] = {
		/* CAN_RX_PDU_ENGINEINFO_ID */
		[0] = {
				.targetRxModuleId = PDUR_MODULE_COM_ID,
				.targetRxPduId = COM_RX_PDU_ENGINEINFO_ID
		}
};
