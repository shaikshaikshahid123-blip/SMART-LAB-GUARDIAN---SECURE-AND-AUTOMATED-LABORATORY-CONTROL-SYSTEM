
/******************************************************************************
 * File Name    : headerfiles.h
 * Project      : SmartLab Guardian
 * Description  : Central header file containing common project headers,
 *                hardware pin definitions and authentication parameters.
 *
 * Hardware     : LPC214x ARM7 Microcontroller
 ******************************************************************************/

#ifndef HEADERFILES_H
#define HEADERFILES_H

/* Microcontroller register definitions. */
#include <LPC214x.h>

/* LCD interface module. */
#include "LCD_defines.h"
#include "lcd.h"

/* Software delay module. */
#include "delay.h"

/* Common data type definitions. */
#include "types.h"

/* Real-Time Clock module. */
#include "rtc.h"

/* Keypad interface module. */
#include "keypad.h"
#include "keypaddefines.h"

/* Menu and authentication modules. */
#include "menu.h"
#include "password.h"

/* Infrared remote-control module. */
#include "tsop_rc5.h"

/* External interrupt module. */
#include "externalswitches.h"

/*******************************************************************************
 * GPIO Pin Configuration
 *
 * LED1   : Port 1, Pin 24
 * LED2   : Port 1, Pin 25
 * BUZZER : Port 1, Pin 26
 ******************************************************************************/

#define LED1        (1U << 24)
#define LED2        (1U << 25)
#define LED_MASK    (LED1 | LED2)
#define BUZZER      (1U << 26)

/*******************************************************************************
 * Password Configuration
 ******************************************************************************/

#define PASSWORD       4444U
#define PASSWORD_LEN   4U

/* Shared remote-control variables, if defined in another source file. */
extern u32 addr;
extern u32 command;
extern u32 toggle;

#endif /* HEADERFILES_H */
