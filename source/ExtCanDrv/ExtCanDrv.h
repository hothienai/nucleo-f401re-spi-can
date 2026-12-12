/*
 * ExtCanDrv.h
 *
 *  Created on: Oct 10, 2026
 *      Author: Ho Thien Ai
 */

#ifndef __EXTCANDRV_H__
#define __EXTCANDRV_H__

#include <stdint.h>
#include "CANSPI.h"

extern uCAN_MSG ExtCanDrv_TxMsg_mailbox;

void ExtCanDrv_init(void);
uint8_t ExtCanDrv_RxMsgEvent_get(void);
void ExtCanDrv_RxMsgEvent_clear(void);
uCAN_MSG * ExtCanDrv_RxMailBox_get(void);
uCAN_MSG * ExtCanDrv_TxMailBox_get(void);
void ExtCanDrv_RxMailBox_clear(void);
void ExtCanDrv_TxMailBox_clear(void);
void ExtCanDrv_transmit(uCAN_MSG * pMsg);

#endif /* __EXTCANDRV_H__ */
