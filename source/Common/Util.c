/*
 * Util.c
 *
 *  Created on: Oct 18, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#include "cmsis_compiler.h"
#include "Util.h"

void Util_Mem_copy( uint8_t * pSrc, uint8_t * pDest, uint8_t len )
{
	for ( uint8_t i = 0; i < len; i++ )
	{
		pDest[i] = pSrc[i];
	}
}

uint16_t Util_U16_convert(const uint8_t * pData)
{
	uint16_t tempData = 0U;

	tempData = ( ( ( uint16_t )pData[0] << 8 ) | ( ( uint16_t )pData[1] << 0 ) );

	return tempData;
}

uint32_t Util_U32_convert(const uint8_t * pData)
{
	uint32_t tempData = 0U;

	tempData = 	( ( ( uint32_t )pData[0] << 24 )
				| ( ( uint32_t )pData[1] << 16 )
				| ( ( uint32_t )pData[2] << 8  )
				| ( ( uint32_t )pData[3] << 0  ) );

	return tempData;
}

uint16_t Util_U16_Endian_revert( uint16_t data)
{
	uint16_t tempData = 0U;

	tempData = __REV16(data);

	return tempData;
}
