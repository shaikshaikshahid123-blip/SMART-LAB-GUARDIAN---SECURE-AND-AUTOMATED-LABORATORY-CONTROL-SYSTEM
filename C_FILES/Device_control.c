

/*------------------------------- Header Files -------------------------------*/

#include "headerfiles.h"
#include "device_control.h"


/*---------------------------- Function Definitions --------------------------*/



void initLED(void)
{
    /* Configure LED and buzzer pins as GPIO outputs */
    IODIR1 |= (LED_MASK | BUZZER);

    /* Switch OFF the buzzer */
    IOCLR1 = BUZZER;

    /* Switch OFF all LEDs */
    IOCLR1 = LED_MASK;
}


/******************************************************************************
 * @brief   Switches all LEDs OFF.
 *
 * @param   None
 * @return  None
 ******************************************************************************/
void AllLEDsOFF(void)
{
    /* Clear all LED output pins */
    IOCLR1 = LED_MASK;
}


/******************************************************************************
 * @brief   Switches all LEDs ON.
 *
 * @param   None
 * @return  None
 ******************************************************************************/
void AllLEDsON(void)
{
    /* Set all LED output pins */
    IOSET1 = LED_MASK;
}


/******************************************************************************
 * @brief   Controls individual LEDs or all LEDs based on a command.
 *
 * @param   command : Command received for device operation.
 * @param   temp    : Pointer to LED1 status variable.
 * @param   temp1   : Pointer to LED2 status variable.
 *
 * @return  None
 *
 * @details Command description:
 *          1  - Switch LED1 ON.
 *          2  - Switch LED1 OFF.
 *          3  - Switch LED2 ON.
 *          4  - Switch LED2 OFF.
 *          5  - Switch all LEDs ON.
 *          6  - Switch all LEDs OFF.
 *          47 - Clear LCD and display current time.
 ******************************************************************************/
void DeviceCntrl(u32 command, u32 *temp, u32 *temp1)
{
    /* Execute the corresponding device operation */
    switch(command)
    {
        case 1:
            /* Switch LED1 ON and update its status */
            IOSET1 = LED1;
            *temp = 1;
            break;

        case 2:
            /* Switch LED1 OFF and update its status */
            IOCLR1 = LED1;
            *temp = 0;
            break;

        case 3:
            /* Switch LED2 ON and update its status */
            IOSET1 = LED2;
            *temp1 = 1;
            break;

        case 4:
            /* Switch LED2 OFF and update its status */
            IOCLR1 = LED2;
            *temp1 = 0;
            break;

        case 5:
            /* Switch both LEDs ON */
            AllLEDsON();

            /* Update the status of both LEDs */
            *temp = 1;
            *temp1 = 1;
            break;

        case 6:
            /* Switch both LEDs OFF */
            AllLEDsOFF();

            /* Update the status of both LEDs */
            *temp = 0;
            *temp1 = 0;
            break;

        case 47:
            /* Clear the LCD before displaying the current time */
            Cmdlcd(CLEAR_LCD);

            /* Display the current RTC time */
            showtime();

            /* Provide a delay for time display */
            delay_ms(1000);
            break;

        default:
            /* Ignore unsupported device commands */
            break;
    }
}


/******************************************************************************
 * @brief   Displays the current status of both LEDs on the LCD.
 *
 * @param   temp  : Current status of LED1 (1 = ON, 0 = OFF).
 * @param   temp1 : Current status of LED2 (1 = ON, 0 = OFF).
 *
 * @return  None
 *
 * @details Displays individual LED status on the first LCD line and
 *          laboratory access status on the second LCD line.
 ******************************************************************************/
void devicestatus(u32 temp, u32 temp1)
{
    /* Check LED1 status and display the corresponding message */
    if(temp == 1)
    {
        Cmdlcd(GOTO_LINE1_POS0);
        Strlcd("L1 ON  ");
    }
    else
    {
        Cmdlcd(GOTO_LINE1_POS0);
        Strlcd("L1 OFF ");
    }

    /* Check LED2 status and display the corresponding message */
    if(temp1 == 1)
    {
        Cmdlcd(GOTO_LINE1_POS0 + 8);
        Strlcd("L2 ON   ");
    }
    else
    {
        Cmdlcd(GOTO_LINE1_POS0 + 8);
        Strlcd("L2 OFF  ");
    }

    /* Display laboratory access information on the second LCD line */
    Cmdlcd(GOTO_LINE2_POS0);
    Strlcd("lab is opened   ");
}


/*------------------------------- End of File --------------------------------*/
