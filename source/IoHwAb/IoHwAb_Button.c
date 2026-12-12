/*
 * IoHwAb_Btn.c
 *
 *  Created on: Oct 15, 2026
 *      Author: Ho Thien Ai<thienaiho95@gmail.com>
 */

#include "IoHwAb_Button.h"
#include "OSA.h"
#include "OBLamp.h"

void IoHwAb_UserButton_notify(void)
{
	Event evt = {OBLAMP_BUTTON_PRESSED_SIG};
	OBLamp_post(&evt);
	OSA_Thread_yield();
}
