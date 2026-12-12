/*
 * Rte.h
 *
 *  Created on: Oct 17, 2026
 *      Author: ADMIN
 */

#ifndef __RTE_H__
#define __RTE_H__

#include <stdint.h>
#include "Lamp_Types.h"
#include "Com.h"

void Rte_OBLampState_write(LampState_t state);

void Rte_EngineStatus_read(uint16_t * pStatus);
void Rte_EngineSpeed_read(uint16_t * pSpeed);

#endif /* __RTE_H__ */
