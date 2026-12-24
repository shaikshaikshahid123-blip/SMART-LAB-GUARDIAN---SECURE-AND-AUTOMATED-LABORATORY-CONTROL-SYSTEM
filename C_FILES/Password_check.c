/******************************************************************************
 * File Name    : passwordcheck.c
 * Project      : SmartLab Guardian
 * Description  : Handles password verification and authentication.
 *
 * Functions:
 *   passwordcheck()    - Reads and verifies the entered password.
 *   passwordchecking() - Repeats password verification until authentication
 *                        is successful.
 ******************************************************************************/

#include "headerfiles.h"
#include <LPC214x.h>

/*******************************************************************************
 * Function Name : passwordcheck
 * Description   : Prompts the user to enter the password and compares the
 *                 entered value with the predefined system password.
 *
 * Parameters    : None
 * Return        : 1 - Password is correct.
 *                 0 - Password is incorrect.
 ******************************************************************************/
int passwordcheck(void)
{
    u32 pass;

    /* Clear the LCD and display the password prompt. */
    Cmdlcd(CLEAR_LCD);
    Cmdlcd(GOTO_LINE1_POS0);
    Strlcd("Enter Password");

    /* Read the password using the configured password length. */
    pass = password(PASSWORD_LEN);

    /* Clear the entered password from the LCD before verification result. */
    Cmdlcd(CLEAR_LCD);

    /* Compare the entered password with the predefined password. */
    if (pass == PASSWORD)
    {
        return 1;       /* Authentication successful. */
    }
    else
    {
        return 0;       /* Authentication failed. */
    }
}

/*******************************************************************************
 * Function Name : passwordchecking
 * Description   : Continuously requests password authentication until the
 *                 user enters the correct password.
 *
 * Parameters    : None
 * Return        : None
 ******************************************************************************/
void passwordchecking(void)
{
    while (1)
    {
        /* Check whether the entered password is valid. */
        if (passwordcheck())
        {
            /* Display the welcome message after successful authentication. */
            Cmdlcd(CLEAR_LCD);
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("WELCOME TO SMART");

            Cmdlcd(GOTO_LINE2_POS0);
            Strlcd("GUARDIAN");

            delay_ms(500);

            /* Exit the authentication loop after successful login. */
            break;
        }
        else
        {
            /* Inform the user that the entered password is incorrect. */
            Cmdlcd(CLEAR_LCD);
            Strlcd("Wrong Password");

            delay_ms(500);
        }
    }
}
