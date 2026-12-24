
/******************************************************************************
 * File Name    : keypad.h
 * Project      : SmartLab Guardian
 * Description  : Contains function declarations for the 4x4 matrix keypad
 *                interface, key scanning, numeric input and password entry.
 *
 * Hardware     : LPC214x ARM7 Microcontroller
 ******************************************************************************/

#ifndef KEYPAD_H
#define KEYPAD_H

#include "types.h"

/*******************************************************************************
 * Function Name : initkpm
 * Description   : Initializes the GPIO pins used by the matrix keypad.
 * Parameters    : None.
 * Return        : None.
 ******************************************************************************/
void initkpm(void);

/*******************************************************************************
 * Function Name : colscan
 * Description   : Checks whether any keypad column is active.
 * Parameters    : None.
 * Return        : int - Indicates the column scan result.
 ******************************************************************************/
int colscan(void);

/*******************************************************************************
 * Function Name : rowcheck
 * Description   : Identifies the active keypad row.
 * Parameters    : None.
 * Return        : u8 - Detected row index.
 ******************************************************************************/
u8 rowcheck(void);

/*******************************************************************************
 * Function Name : colcheck
 * Description   : Identifies the active keypad column.
 * Parameters    : None.
 * Return        : u8 - Detected column index.
 ******************************************************************************/
u8 colcheck(void);

/*******************************************************************************
 * Function Name : keyscan
 * Description   : Scans the matrix keypad and returns the detected key.
 * Parameters    : None.
 * Return        : u8 - ASCII value of the pressed key.
 ******************************************************************************/
u8 keyscan(void);

/*******************************************************************************
 * Function Name : ReadNum
 * Description   : Reads a numeric value from the keypad.
 * Parameters    : None.
 * Return        : u32 - Numeric value entered by the user.
 ******************************************************************************/
u32 ReadNum(void);

/*******************************************************************************
 * Function Name : Readnum2
 * Description   : Reads numeric input and returns the result through pointers.
 * Parameters    : u32 * - Pointer to the numeric result.
 *                 u8 *  - Pointer to the input length or related status.
 * Return        : None.
 ******************************************************************************/
void Readnum2(u32 *, u8 *);

/*******************************************************************************
 * Function Name : password
 * Description   : Reads a password from the keypad using the specified
 *                 password length.
 * Parameters    : u32 - Required password length.
 * Return        : u32 - Numeric password entered by the user.
 ******************************************************************************/
u32 password(u32);

#endif /* KEYPAD_H */
