/******************************************************************************
 * File Name    : password.h
 * Project      : SMARTLAB GUARDIAN
 * Description  : Function declarations for password authentication.
 * Target MCU   : LPC2148 (ARM7)
 ******************************************************************************/

#ifndef PASSWORD_H
#define PASSWORD_H

/*===========================================================================
 * Function Name : passwordchecking
 * Description   : Repeatedly requests password authentication until the
 *                 user enters the correct password.
 * Parameters    : None
 * Return        : None
 *===========================================================================*/
void passwordchecking(void);

/*===========================================================================
 * Function Name : passwordcheck
 * Description   : Reads the password entered through the keypad and
 *                 compares it with the predefined password.
 * Parameters    : None
 * Return        : 1 - Password is correct.
 *                 0 - Password is incorrect.
 *===========================================================================*/
int passwordcheck(void);

#endif /* PASSWORD_H */
