/*
 * Lamp_Types.h
 *
 *  Created on: Oct 15, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __LAMP_TYPES_H__
#define __LAMP_TYPES_H__

#include <stdint.h>

typedef uint8_t LampState_t;

#define LAMP_OFF_STATE			((LampState_t)0x00U)
#define LAMP_ON_STATE			((LampState_t)0x01U)
#define LAMP_INVALID_STATE		((LampState_t)0xFFU)

#endif /* __LAMP_TYPES_H__ */
