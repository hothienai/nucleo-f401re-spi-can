/*
 * Util.h
 *
 *  Created on: Oct 18, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#ifndef __UTIL_H__
#define __UTIL_H__

#include <stdint.h>

void Util_Mem_copy(uint8_t * pSrc, uint8_t * pDest, uint8_t len);
uint16_t Util_U16_convert(const uint8_t * pData);
uint32_t Util_U32_convert(const uint8_t * pData);
uint16_t Util_U16_Endian_revert(uint16_t data);

#endif /* __UTIL_H__ */
