/*
 * SchM.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Ho Thien Ai <thienaiho95@gmail.com>
 */

#ifndef __SCHM_H__
#define __SCHM_H__

void SchM_init(void);
void SchM_Semaphore_create(void);
void SchM_Timer_create(void);
void SchM_Timer_start(void);
void SchM_eventCreate(void);
void SchM_MsgQueue_create(void);
void SchM_Task_create(void);

#endif /* __SCHM_H__ */
