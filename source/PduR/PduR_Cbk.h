/*
 * PduR_Cbk.h
 *
 *  Created on: Oct 9, 2026
 *      Author: Ho Thien Ai
 */

#ifndef __PDUR_CBK_H__
#define __PDUR_CBK_H__

#include "ComStack_Types.h"

void PduR_CanRx_notify(Can_RxPduId canRxPduId, PduInfo_st * pduInfoPtr);

#endif /* __PDUR_CBK_H__ */
