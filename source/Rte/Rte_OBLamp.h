/*
 * Rte_OBLamp.h
 *
 *  Created on: Oct 15, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __RTE_OBLAMP_H__
#define __RTE_OBLAMP_H__

#include "IoHwAb_Lamp.h"
#include "Lamp_Types.h"

#define Rte_Call_OBLamp_getState( pState )			IoHwAb_OBLamp_getState( pState )
#define Rte_Call_OBLamp_turnOn()					IoHwAb_OBLamp_setState( LAMP_ON_STATE )
#define Rte_Call_OBLamp_turnOff()					IoHwAb_OBLamp_setState( LAMP_OFF_STATE )
#define Rte_Call_OBLamp_toggle()					IoHwAb_OBLamp_toggleState()

#endif /* __RTE_OBLAMP_H__ */
