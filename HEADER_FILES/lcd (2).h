
/******************************************************************************
 * File Name    : lcd.h
 * Project      : SmartLab Guardian
 * Description  : Contains function declarations for the 16x2 LCD interface,
 *                character/string display, numeric conversion and CGRAM
 *                custom-character operations.
 *
 * Hardware     : LPC214x ARM7 Microcontroller
 ******************************************************************************/

#ifndef LCD_H
#define LCD_H

#include "types.h"

/*******************************************************************************
 * Function Name : initlcd
 * Description   : Initializes the LCD in 8-bit, two-line operating mode.
 * Parameters    : None.
 * Return        : None.
 ******************************************************************************/
void initlcd(void);

/*******************************************************************************
 * Function Name : Writelcd
 * Description   : Sends an 8-bit data value to the LCD.
 * Parameters    : dat - Data byte to be written.
 * Return        : None.
 ******************************************************************************/
void Writelcd(u8 dat);

/*******************************************************************************
 * Function Name : Cmdlcd
 * Description   : Sends a command instruction to the LCD.
 * Parameters    : cmd - LCD command byte.
 * Return        : None.
 ******************************************************************************/
void Cmdlcd(u8 cmd);

/*******************************************************************************
 * Function Name : Charlcd
 * Description   : Displays a single character on the LCD.
 * Parameters    : asciival - ASCII character to be displayed.
 * Return        : None.
 ******************************************************************************/
void Charlcd(u8 asciival);

/*******************************************************************************
 * Function Name : Initlcd
 * Description   : Alternative LCD initialization function declaration.
 * Parameters    : None.
 * Return        : None.
 ******************************************************************************/
void Initlcd(void);

/*******************************************************************************
 * Function Name : Strlcd
 * Description   : Displays a null-terminated string on the LCD.
 * Parameters    : String pointer containing the characters to display.
 * Return        : None.
 ******************************************************************************/
void Strlcd(s8 *);

/*******************************************************************************
 * Function Name : u32lcd
 * Description   : Displays an unsigned 32-bit integer on the LCD.
 * Parameters    : n - Unsigned integer to be displayed.
 * Return        : None.
 ******************************************************************************/
void u32lcd(u32);

/*******************************************************************************
 * Function Name : s32lcd
 * Description   : Displays a signed 32-bit integer on the LCD.
 * Parameters    : n - Signed integer to be displayed.
 * Return        : None.
 ******************************************************************************/
void s32lcd(s32);

/*******************************************************************************
 * Function Name : f32lcd
 * Description   : Displays a floating-point value with the specified number
 *                 of decimal places.
 * Parameters    : FN  - Floating-point value.
 *                 nDP - Number of decimal places.
 * Return        : None.
 ******************************************************************************/
void f32lcd(f32, u8);

/*******************************************************************************
 * Function Name : BuildCGRAM
 * Description   : Writes custom character pattern bytes into LCD CGRAM.
 * Parameters    : p      - Pointer to the character pattern data.
 *                 nBytes - Number of pattern bytes to write.
 * Return        : None.
 ******************************************************************************/
void BuildCGRAM(u8 *, u8);

#endif /* LCD_H */
