/*
 * Can_Cbk.h
 *
 *  Created on: Oct 9, 2026
 *      Author: Ho Thien Ai
 */

#ifndef __CAN_CBK_H__
#define __CAN_CBK_H__

#include "Can.h"

void Can_RxIndication( uCAN_MSG * pCanRxMsg );
void Can_RxMessage_post(uCAN_MSG * RxMsg);

#endif /* __CAN_CBK_H__ */
