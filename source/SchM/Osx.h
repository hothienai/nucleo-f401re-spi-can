/*
 * Osx.h
 *
 *  Created on: Oct 23, 2026
 *      Author: Ho Thien Ai <thienaiho95@gmail.com>
 */

#ifndef __OSX_H__
#define __OSX_H__

void OSX_init( void );
void OSX_Task_50ms( void );
void OSX_Task_100ms( void );

/* Reserved for testing */
void OSX_AppTest_togglePin(void);
void OSX_AppTest_setPin(void);
void OSX_AppTest_resetPin(void);

#endif /* __OSX_H__ */
