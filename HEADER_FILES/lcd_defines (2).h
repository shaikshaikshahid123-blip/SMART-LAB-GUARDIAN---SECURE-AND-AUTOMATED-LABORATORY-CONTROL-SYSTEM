
/******************************************************************************
 * File Name    : lcd_defines.h
 * Project      : SmartLab Guardian
 * Description  : Defines HD44780 LCD command instructions, GPIO pin
 *                assignments and LCD interface configuration.
 *
 * Hardware     : LPC214x ARM7 Microcontroller
 * LCD          : HD44780-compatible 16x2 LCD
 ******************************************************************************/

#ifndef LCD_DEFINES_H
#define LCD_DEFINES_H

/*******************************************************************************
 * HD44780 LCD Command Definitions
 ******************************************************************************/

/* Clear the LCD display and return the cursor to the home position. */
#define CLEAR_LCD           0x01

/* Return the cursor to the home position. */
#define RET_CUR_HOME        0x02

/* Move the cursor to the right after writing a character. */
#define SHIFT_CUR_RIGHT     0x06

/* Move the cursor to the left after writing a character. */
#define SHIFT_CUR_LEFT      0x07

/* Turn OFF the display. */
#define DSP_OFF             0x08

/* Turn ON the display and turn OFF the cursor. */
#define DSP_ON_CUR_OFF      0x0C

/* Turn ON the display and cursor. */
#define DSP_ON_CUR_ON       0x0E

/* Turn ON the display with a blinking cursor. */
#define DSP_ON_CUR_BLK      0x0F

/* Shift the entire display to the left. */
#define SHIFT_DSP_LEFT      0x10

/* Shift the entire display to the right. */
#define SHIFT_DSP_RIGHT     0x14

/* Configure the LCD for 8-bit, single-line operation. */
#define MODE_8BIT_1LINE     0x30

/* Configure the LCD for 4-bit, single-line operation. */
#define MODE_4BIT_1LINE     0x20

/* Configure the LCD for 8-bit, two-line operation. */
#define MODE_8BIT_2LINE     0x38

/* Configure the LCD for 4-bit, two-line operation. */
#define MODE_4BIT_2LINE     0x28

/*******************************************************************************
 * LCD DDRAM Address Definitions
 ******************************************************************************/

/* Set the cursor to the first position of LCD line 1. */
#define GOTO_LINE1_POS0     0x80

/* Set the cursor to the first position of LCD line 2. */
#define GOTO_LINE2_POS0     0xC0

/* Starting address for LCD line 3 on compatible displays. */
#define GOTO_LINE3_POS0     0x94

/* Starting address for LCD line 4 on compatible displays. */
#define GOTO_LINE4_POS0     0xD4

/* Starting address of LCD Character Generator RAM. */
#define GOTO_CGRAM_START    0x40

/*******************************************************************************
 * LCD GPIO Pin Configuration
 *
 * LCD data bus : P0.8 to P0.15
 * LCD RS       : P0.17
 * LCD RW       : P0.19
 * LCD EN       : P0.18
 ******************************************************************************/

#define LCD_DATA            8
#define LCD_RS              17
#define LCD_RW              19
#define LCD_EN              18

/*******************************************************************************
 * LCD Interface Selection
 ******************************************************************************/

/* LCD interface configuration value from the original project. */
#define LCD_MODE            4

#endif /* LCD_DEFINES_H */
