/*
 * Com_Cbk.h
 *
 *  Created on: Oct 5, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __COM_CBK_H__
#define __COM_CBK_H__

#include "ComStack_Types.h"

void Com_Rx_notify(RxPduId rxPduId, const PduInfo_st * PduInfoPtr);

#endif /* __COM_CBK_H__ */
