/*
 * PduR.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Ho Thien Ai
 */

#ifndef __PDUR_H__
#define __PDUR_H__

#include "ComStack_Types.h"

extern PduInfo_st PduR_RxPdu_EngineInfo;
extern PduInfo_st PduR_TxPdu_OBLamp;

void PduR_Init( void );
void PduR_Com_transmit( TxPduId txPduId, const PduInfo_st * pduInfoPtr );

#endif /* __PDUR_H__ */
