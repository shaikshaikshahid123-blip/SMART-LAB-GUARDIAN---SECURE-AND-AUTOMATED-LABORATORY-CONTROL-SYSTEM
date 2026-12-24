
/******************************************************************************
 * @file    LCD.c
 * @brief   Provides LCD interfacing and display utility functions.
 *
 * @project SmartLab Guardian
 * @target  ARM7 - LPC2148
 *
 * @details This module provides functions for initializing and controlling
 *          an 8-bit, 16x2 LCD display.
 *
 *          Supported operations:
 *          1. LCD command transmission.
 *          2. LCD character and string display.
 *          3. Unsigned and signed integer display.
 *          4. Floating-point number display.
 *          5. Custom character generation using CGRAM.
 *
 ******************************************************************************/

/*------------------------------- Header Files -------------------------------*/

#include "types.h"
#include <LPC214x.h>
#include "macros.h"
#include "lcd_defines.h"
#include "delay.h"
#include "lcd.h"


/*---------------------------- LCD Data Transmission -------------------------*/

/******************************************************************************
 * @brief   Sends an 8-bit data or command value to the LCD.
 *
 * @param   dat : 8-bit value to be transmitted.
 *
 * @return  None
 *
 * @details Places the data on the LCD data pins and generates an
 *          Enable pulse to transfer the value to the LCD controller.
 ******************************************************************************/
void Writelcd(u8 dat)
{
    /* Place 8-bit data on the LCD data pins */
    WRITEBYTE(IOPIN0, LCD_DATA, dat);

    /* Configure LCD for write operation */
    IOCLR0 = (1 << LCD_RW);

    /* Generate HIGH-to-LOW Enable pulse */
    IOSET0 = (1 << LCD_EN);

    /* Provide Enable pulse width */
    delay_us(1);

    /* Complete the Enable pulse */
    IOCLR0 = (1 << LCD_EN);

    /* Allow LCD controller to process the transmitted value */
    delay_ms(2);
}


/*----------------------------- LCD Command ----------------------------------*/

/******************************************************************************
 * @brief   Sends a command instruction to the LCD.
 *
 * @param   cmd : LCD command byte.
 *
 * @return  None
 *
 * @details Clears the Register Select pin to select the instruction
 *          register before transmitting the command.
 ******************************************************************************/
void Cmdlcd(u8 cmd)
{
    /* Select LCD instruction register */
    IOCLR0 = (1 << LCD_RS);

    /* Transmit the command byte */
    Writelcd(cmd);
}


/*----------------------------- LCD Character --------------------------------*/

/******************************************************************************
 * @brief   Displays a single character on the LCD.
 *
 * @param   asciival : ASCII character to be displayed.
 *
 * @return  None
 *
 * @details Sets the Register Select pin to select the data register
 *          before transmitting the character.
 ******************************************************************************/
void Charlcd(u8 asciival)
{
    /* Select LCD data register */
    IOSET0 = (1 << LCD_RS);

    /* Transmit the ASCII character */
    Writelcd(asciival);
}


/*----------------------------- LCD Initialization ---------------------------*/

/******************************************************************************
 * @brief   Initializes the 16x2 LCD in 8-bit operating mode.
 *
 * @param   None
 * @return  None
 *
 * @details Configures LCD control and data pins as GPIO outputs and
 *          executes the standard LCD initialization sequence.
 ******************************************************************************/
void initlcd(void)
{
    /* Configure LCD data and control pins as GPIO outputs */
    IODIR0 |= ((0xFF << LCD_DATA) |
               (1 << LCD_RS) |
               (1 << LCD_RW) |
               (1 << LCD_EN));

    /* Wait for LCD power supply stabilization */
    delay_ms(15);

    /* Initialize LCD in 8-bit mode */
    Cmdlcd(0x30);

    /* Wait for LCD controller initialization */
    delay_ms(4);

    /* Send initialization command again */
    delay_us(100);
    Cmdlcd(0x30);

    /* Send initialization command for the third time */
    delay_us(100);
    Cmdlcd(0x30);

    /* Configure LCD for 8-bit, 2-line operation */
    Cmdlcd(MODE_8BIT_2LINE);

    /* Enable display and disable cursor */
    Cmdlcd(DSP_ON_CUR_OFF);

    /* Clear the LCD display */
    Cmdlcd(CLEAR_LCD);

    /* Set cursor movement direction to the right */
    Cmdlcd(SHIFT_CUR_RIGHT);
}


/*------------------------------ String Display ------------------------------*/

/******************************************************************************
 * @brief   Displays a null-terminated string on the LCD.
 *
 * @param   s : Pointer to the string to be displayed.
 *
 * @return  None
 *
 * @details Transmits each character sequentially until the null
 *          termination character is encountered.
 ******************************************************************************/
void Strlcd(s8 *s)
{
    /* Continue until the end of the string is reached */
    while(*s)
    {
        /* Display the current character */
        Charlcd(*s);

        /* Move to the next character */
        s++;
    }
}


/*-------------------------- Unsigned Integer Display ------------------------*/

/******************************************************************************
 * @brief   Displays an unsigned 32-bit integer on the LCD.
 *
 * @param   n : Unsigned integer value.
 *
 * @return  None
 *
 * @details Extracts individual decimal digits using modulo and division
 *          operations, then displays them in the correct order.
 ******************************************************************************/
void u32lcd(u32 n)
{
    u8 digit_array[10];
    s32 index = 0;

    /* Handle zero as a special case */
    if(n == 0)
    {
        Charlcd('0');
    }
    else
    {
        /* Extract decimal digits in reverse order */
        while(n > 0)
        {
            /* Store the least significant digit */
            digit_array[index] = (n % 10) + '0';

            /* Remove the extracted digit */
            n = n / 10;

            /* Move to the next array position */
            index++;
        }

        /* Display digits in the correct order */
        for(index--; index >= 0; index--)
        {
            Charlcd(digit_array[index]);
        }
    }
}


/*--------------------------- Signed Integer Display -------------------------*/

/******************************************************************************
 * @brief   Displays a signed 32-bit integer on the LCD.
 *
 * @param   sn : Signed integer value.
 *
 * @return  None
 *
 * @details Checks the sign of the number, displays a minus sign when
 *          necessary and then displays the absolute numeric value.
 ******************************************************************************/
void s32lcd(s32 sn)
{
    u32 magnitude;

    /* Check whether the input value is negative */
    if(sn < 0)
    {
        /* Display the negative sign */
        Charlcd('-');

        /* Convert to unsigned magnitude without signed overflow */
        magnitude = (u32)(-(sn + 1)) + 1;
    }
    else
    {
        /* Convert positive value to unsigned magnitude */
        magnitude = (u32)sn;
    }

    /* Display the numeric magnitude */
    u32lcd(magnitude);
}


/*------------------------- Floating-Point Display ---------------------------*/

/******************************************************************************
 * @brief   Displays a floating-point number on the LCD.
 *
 * @param   FN  : Floating-point value to be displayed.
 * @param   nDP : Number of decimal places to display.
 *
 * @return  None
 *
 * @details Separates the integer and fractional portions of the number
 *          and displays them with the requested decimal precision.
 ******************************************************************************/
void f32lcd(f32 FN, u8 nDP)
{
    u32 integer_part;
    u32 digit;
    u32 i;
    f32 fraction;

    /* Check whether the floating-point value is negative */
    if(FN < 0.0)
    {
        /* Display the negative sign */
        Charlcd('-');

        /* Convert the value to positive */
        FN = -FN;
    }

    /* Extract the integer portion */
    integer_part = (u32)FN;

    /* Display the integer portion */
    u32lcd(integer_part);

    /* Display the decimal point */
    Charlcd('.');

    /* Extract and display fractional digits */
    fraction = FN - integer_part;

    for(i = 0; i < nDP; i++)
    {
        /* Shift the next fractional digit into the integer position */
        fraction = fraction * 10.0;

        /* Extract the next decimal digit */
        digit = (u32)fraction;

        /* Display the extracted digit */
        Charlcd((u8)(digit + '0'));

        /* Remove the displayed digit */
        fraction = fraction - digit;
    }
}


/*------------------------- Custom Character Generation ----------------------*/

/******************************************************************************
 * @brief   Creates custom characters in the LCD CGRAM.
 *
 * @param   p      : Pointer to custom character pattern data.
 * @param   nBytes : Number of pattern bytes to be transmitted.
 *
 * @return  None
 *
 * @details Selects the LCD CGRAM address, writes the custom character
 *          pattern bytes and returns the cursor to the first LCD line.
 ******************************************************************************/
void BuildCGRAM(u8 *p, u8 nBytes)
{
    u32 index;

    /* Select the starting address of LCD CGRAM */
    Cmdlcd(GOTO_CGRAM_START);

    /* Configure LCD for write operation */
    IOCLR0 = (1 << LCD_RW);

    /* Transfer custom character pattern data to CGRAM */
    for(index = 0; index < nBytes; index++)
    {
        /* Write the current pattern byte */
        Writelcd(p[index]);
    }

    /* Return LCD cursor to the first line */
    Cmdlcd(GOTO_LINE1_POS0);
}


/*------------------------------- End of File --------------------------------*/
