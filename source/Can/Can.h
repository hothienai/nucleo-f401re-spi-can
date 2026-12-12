/*
 * Can.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Ho Thien Ai
 */

#ifndef __CAN_H__
#define __CAN_H__

#include <stdint.h>
#include "ComStack_Types.h"
#include "CANSPI.h"
#include "OSA.h"

typedef struct {
    uint32_t Id;
    uint8_t Dlc;
    uint8_t Sdu[8];
} CanPdu_st;

/* Engine Control related IDs: 0x200 to 0x3FF */

/* Body Control related IDs: 0x300 - 0x5FF */

/* Infotainment related IDs: 0x600 - 0x6FF */

/* Diagnostics related IDs: 0x700 - 0x7FF */

void Can_init(void);
void Can_MsgQueue_create(void);
void Can_transmit(TxPduId txPduId, const PduInfo_st * pduInfoPtr);
void Can_MainFunction_Rx(void);
void Can_RxMessage_task(void * argument);
void Can_MainFunction_Tx(void);

#endif /* __CAN_H__ */
