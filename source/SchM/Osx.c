/*
 * Osx.c
 *
 *  Created on: Oct 23, 2026
 *      Author: Ho Thien Ai <thienaiho95@gmail.com>
 */

#include "IoHwAb_Lamp.h"
#include "OBLamp.h"
#include "Osx.h"
#include "stm32f4xx_hal.h"
#include "ExtCanDrv.h"
#include "Can.h"
#include "PduR.h"
#include "Com.h"

#define APP_TEST_PIN 		( GPIO_PIN_1 )
#define APP_TEST_PORT 		( GPIOA )

static void Bsw_init( void )
{
	IoHwAb_init();
	ExtCanDrv_init();
	Can_init();
	PduR_Init();
	Com_init();
}

static void App_init( void )
{
}

static void App_Task_50ms( void )
{
	//App_taskMain();
}

static void Bsw_Task_50ms( void )
{
	Com_MainFunction_Tx();
	Can_MainFunction_Tx();
}

static void App_Task_100ms(void)
{

}

void OSX_init(void)
{
	Bsw_init();
	App_init();
}

void OSX_Task_50ms( void )
{
	Bsw_Task_50ms();
	App_Task_50ms();
}

void OSX_Task_100ms( void )
{
	App_Task_100ms();
}

void OSX_Task_CanRX(void)
{
	Can_MainFunction_Rx();
	Com_MainFunction_Rx();
}

void OSX_AppTest_togglePin(void)
{
	HAL_GPIO_TogglePin(APP_TEST_PORT, APP_TEST_PIN);
}

void OSX_AppTest_setPin(void)
{
	HAL_GPIO_WritePin(APP_TEST_PORT, APP_TEST_PIN, GPIO_PIN_SET);
}

void OSX_AppTest_resetPin(void)
{
	HAL_GPIO_WritePin(APP_TEST_PORT, APP_TEST_PIN, GPIO_PIN_RESET);
}
