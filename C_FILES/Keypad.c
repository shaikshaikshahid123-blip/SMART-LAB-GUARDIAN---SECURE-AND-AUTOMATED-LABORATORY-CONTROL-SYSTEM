/*------------------------------- Header Files -------------------------------*/

#include <LPC214x.h>
#include "keypad.h"
#include "lcd.h"
#include "keypaddefines.h"
#include "LCD_defines.h"
#include "types.h"
#include "delay.h"


/*---------------------------- Keypad Lookup Table ---------------------------*/

/* Stores the corresponding character for each keypad row and column */
u8 kpmLUT[4][4] =
{
    {'1', '2', '3', '/'},
    {'4', '5', '6', 'x'},
    {'7', '8', '9', '-'},
    {'c', '0', '=', '+'}
};


/*-------------------------- Keypad Initialization ---------------------------*/

/******************************************************************************
 * @brief   Initializes the keypad GPIO pins.
 *
 * @param   None
 * @return  None
 *
 * @details Configures four row pins as output pins and four column pins
 *          as input pins.
 ******************************************************************************/
void initkpm(void)
{
    /* Configure keypad row pins as GPIO outputs */
    IODIR1 |= (1 << ROW0);
    IODIR1 |= (1 << ROW1);
    IODIR1 |= (1 << ROW2);
    IODIR1 |= (1 << ROW3);

    /* Configure keypad column pins as GPIO inputs */
    IODIR1 &= ~(1 << COL0);
    IODIR1 &= ~(1 << COL1);
    IODIR1 &= ~(1 << COL2);
    IODIR1 &= ~(1 << COL3);

    /* Set all keypad rows HIGH during initialization */
    IOSET1 = (1 << ROW0) | (1 << ROW1) |
             (1 << ROW2) | (1 << ROW3);
}


/*---------------------------- Column Scanning -------------------------------*/

/******************************************************************************
 * @brief   Checks whether any keypad key is pressed.
 *
 * @param   None
 * @return  1 - No key is pressed.
 *          0 - A key is pressed.
 *
 * @details Reads all four column input pins. When a key is pressed,
 *          the corresponding column becomes LOW.
 ******************************************************************************/
int colscan(void)
{
    int status;

    /* Read all four column pins and check their logic levels */
    status = (((IOPIN1 >> COL0) & 1) &
              ((IOPIN1 >> COL1) & 1) &
              ((IOPIN1 >> COL2) & 1) &
              ((IOPIN1 >> COL3) & 1));

    return status;
}


/*----------------------------- Row Detection --------------------------------*/

/******************************************************************************
 * @brief   Identifies the row containing the pressed key.
 *
 * @param   None
 * @return  Row number (0 to 3).
 *          0xFF - No valid row detected.
 *
 * @details Activates one row at a time by driving it LOW and checks
 *          the column inputs to identify the active row.
 ******************************************************************************/
u8 rowcheck(void)
{
    u8 row;

    /* Initialize row result with an invalid value */
    row = 0xFF;

    /*---------------- Check Row 0 ----------------*/

    /* Activate ROW0 and deactivate remaining rows */
    IOCLR1 = (1 << ROW0);
    IOSET1 = (1 << ROW1) | (1 << ROW2) | (1 << ROW3);

    /* Check whether a key is pressed in ROW0 */
    if(colscan() == 0)
    {
        row = 0;
    }

    /*---------------- Check Row 1 ----------------*/

    else
    {
        /* Activate ROW1 */
        IOSET1 = (1 << ROW0);
        IOCLR1 = (1 << ROW1);

        /* Check whether a key is pressed in ROW1 */
        if(colscan() == 0)
        {
            row = 1;
        }

        /*---------------- Check Row 2 ----------------*/

        else
        {
            /* Activate ROW2 */
            IOSET1 = (1 << ROW1);
            IOCLR1 = (1 << ROW2);

            /* Check whether a key is pressed in ROW2 */
            if(colscan() == 0)
            {
                row = 2;
            }

            /*---------------- Check Row 3 ----------------*/

            else
            {
                /* Activate ROW3 */
                IOSET1 = (1 << ROW2);
                IOCLR1 = (1 << ROW3);

                /* Check whether a key is pressed in ROW3 */
                if(colscan() == 0)
                {
                    row = 3;
                }
            }
        }
    }

    /* Set all keypad rows LOW as in the original implementation */
    IOCLR1 = (1 << ROW0) | (1 << ROW1) |
             (1 << ROW2) | (1 << ROW3);

    return row;
}


/*---------------------------- Column Detection ------------------------------*/

/******************************************************************************
 * @brief   Identifies the column containing the pressed key.
 *
 * @param   None
 * @return  Column number (0 to 3).
 *          0xFF - No valid column detected.
 ******************************************************************************/
u8 colcheck(void)
{
    u8 col;

    /* Initialize column result with an invalid value */
    col = 0xFF;

    /* Check whether COL0 is LOW */
    if(((IOPIN1 >> COL0) & 1) == 0)
    {
        col = 0;
    }

    /* Check whether COL1 is LOW */
    else if(((IOPIN1 >> COL1) & 1) == 0)
    {
        col = 1;
    }

    /* Check whether COL2 is LOW */
    else if(((IOPIN1 >> COL2) & 1) == 0)
    {
        col = 2;
    }

    /* Check whether COL3 is LOW */
    else if(((IOPIN1 >> COL3) & 1) == 0)
    {
        col = 3;
    }

    return col;
}


/*------------------------------ Key Scanning --------------------------------*/

/******************************************************************************
 * @brief   Scans the keypad and identifies the pressed key.
 *
 * @param   None
 * @return  Character corresponding to the pressed keypad key.
 *
 * @details Waits for a key press, identifies its row and column,
 *          retrieves the corresponding character from the lookup table
 *          and waits for the key to be released.
 ******************************************************************************/
u8 keyscan(void)
{
    u8 row;
    u8 col;
    u8 key_value;

    /* Wait until a keypad key is pressed */
    while(colscan());

    /* Identify the pressed key row */
    row = rowcheck();

    /* Identify the pressed key column */
    col = colcheck();

    /* Validate row and column before accessing the lookup table */
    if((row >= 4) || (col >= 4))
    {
        return 0;
    }

    /* Retrieve the corresponding key character */
    key_value = kpmLUT[row][col];

    /* Wait until the pressed key is released */
    while(!colscan());

    return key_value;
}


/*---------------------------- Password Handling -----------------------------*/

/******************************************************************************
 * @brief   Reads a password through the keypad.
 *
 * @param   passlen : Maximum number of password digits.
 *
 * @return  Numeric password entered by the user.
 *
 * @details Accepts numeric keypad inputs, displays masked characters
 *          on the LCD and supports backspace using the 'x' key.
 ******************************************************************************/
u32 password(u32 passlen)
{
    u32 key_value;
    u32 sum;
    u32 count;
    u32 entered;

    /* Initialize password variables */
    sum = 0;
    count = 0;
    entered = 0;

    /* Continue accepting input until the required length is reached */
    while(count < passlen)
    {
        /* Read the next keypad character */
        key_value = keyscan();

        /* Check whether the entered character is a digit */
        if((key_value >= '0') && (key_value <= '9'))
        {
            /* Update password value */
            sum = (sum * 10) + (key_value - '0');

            /* Update entered digit count */
            count++;

            /* Mark that at least one digit has been entered */
            entered = 1;

            /* Display masked password character */
            Cmdlcd(GOTO_LINE2_POS0 + count - 1);
            Charlcd('*');

            /* Wait until the key is completely released */
            while(colscan() == 0);
        }

        /* Check whether the backspace key is pressed */
        else if((key_value == 'x') && (entered == 1))
        {
            /* Remove the last entered digit */
            count--;
            sum /= 10;

            /* Clear the last displayed password character */
            Cmdlcd(GOTO_LINE2_POS0 + count);
            Charlcd(' ');

            /* Reset entered status when no digits remain */
            if(count == 0)
            {
                entered = 0;
            }
        }

        /* Provide a small delay for input processing */
        delay_ms(50);
    }

    return sum;
}


/*---------------------------- Numeric Input ---------------------------------*/

/******************************************************************************
 * @brief   Reads a numeric value through the keypad.
 *
 * @param   None
 * @return  Numeric value entered by the user.
 *
 * @details Accepts numeric characters, displays the entered number on
 *          the LCD, supports backspace using 'x' and confirms input
 *          using the '=' key.
 ******************************************************************************/
u32 ReadNum(void)
{
    u32 key_value;
    u32 sum;
    u32 count;

    /* Initialize numeric input variables */
    sum = 0;
    count = 0;

    /* Continue reading keypad input until confirmation */
    while(1)
    {
        /* Read the next keypad character */
        key_value = keyscan();

        /* Check whether the entered character is a digit */
        if((key_value >= '0') && (key_value <= '9'))
        {
            /* Update the numeric value */
            sum = (sum * 10) + (key_value - '0');

            /* Increment the number of entered digits */
            count++;

            /* Move cursor to the beginning of LCD second line */
            Cmdlcd(GOTO_LINE2_POS0);

            /* Display the current numeric value */
            u32lcd(sum);

            /* Wait until the key is released */
            while(colscan() == 0);
        }

        /* Check whether the backspace key is pressed */
        else if((key_value == 'x') && (count > 0))
        {
            /* Remove the last entered digit */
            sum /= 10;

            /* Decrease the digit count */
            count--;

            /* Move cursor to the last digit position */
            Cmdlcd(GOTO_LINE2_POS0 + count);

            /* Clear the deleted digit from the LCD */
            Charlcd(' ');

            /* Reset digit count when the value becomes zero */
            if(sum == 0)
            {
                count = 0;
            }
        }

        /* Check whether the input confirmation key is pressed */
        else if(key_value == '=')
        {
            /* Clear the LCD after confirming the input */
            Cmdlcd(CLEAR_LCD);

            /* Wait until the confirmation key is released */
            while(colscan() == 0);

            /* Exit the numeric input loop */
            break;
        }

        /* Provide a small delay for input processing */
        delay_ms(100);
    }

    return sum;
}


/*------------------------------- End of File --------------------------------*/
