/******************************************************************************
 * File Name    : main.c
 * Project      : SmartLab Guardian
 * Description  : Main application program responsible for integrating all
 *                hardware and software modules of the SmartLab Guardian.
 *
 * Main Features:
 *   1. LCD, keypad, LED and RTC initialization.
 *   2. Password-based system authentication.
 *   3. RTC-based laboratory access scheduling.
 *   4. IR remote-based device control.
 *   5. Menu-based RTC configuration.
 *   6. External interrupt-based emergency handling.
 ******************************************************************************/

#include <LPC214x.h>
#include "headerfiles.h"
#include "device_control.h"
#include "rtc.h"

/* Flags shared between interrupt service routines and the main program. */
volatile int flag  = 0;       /* Indicates an EINT0 interrupt event. */
volatile int flag1 = 0;       /* Indicates an EINT3 emergency event. */

/*******************************************************************************
 * Function Name : main
 * Description   : Initializes the SmartLab Guardian system and continuously
 *                 monitors laboratory access, remote commands and interrupts.
 *
 * Parameters    : None
 * Return        : Does not return during normal embedded operation.
 ******************************************************************************/
int main(void)
{
    /* Variables used for IR remote communication and device control. */
    u32 addr = 0;
    u32 command = 0;
    u32 toggle = 0;

    /* Software status of the two controlled laboratory devices. */
    u32 temp = 0;
    u32 temp1 = 0;

    /* Tracks the initial RTC display operation. */
    u32 rtc_flag = 0;

    /**************************************************************************
     * SYSTEM INITIALIZATION
     **************************************************************************/

    /* Initialize the LCD display module. */
    initlcd();

    /* Initialize the matrix keypad module. */
    initkpm();

    /* Configure the LED and buzzer GPIO pins. */
    initLED();

    /* Initialize and enable the Real-Time Clock. */
    initRTC();

    /* Configure the external interrupt controllers. */
    Init_Interrupt();

    /* Authenticate the user before allowing system operation. */
    passwordchecking();

    /* Clear the LCD after successful authentication. */
    Cmdlcd(CLEAR_LCD);

    /**************************************************************************
     * MAIN APPLICATION LOOP
     **************************************************************************/

    while (1)
    {
        /* Check whether the current RTC time permits laboratory access. */
        if (Islabtime())
        {
            /* Display the current status of the controlled devices. */
            devicestatus(temp, temp1);

            /******************************************************************
             * IR REMOTE AND INTERRUPT MONITORING
             ******************************************************************/

            /*
             * Continue monitoring until a valid IR command is received.
             * Interrupt events are also handled inside this loop.
             */
            while (readrc5(&addr, &command, &toggle) == 0)
            {
                /* Display the current time and laboratory status initially. */
                if (rtc_flag == 0)
                {
                    showtime();

                    Cmdlcd(GOTO_LINE2_POS0);
                    Strlcd("lab is opened  ");
                }

                /* Check for the normal menu interrupt event. */
                if (flag)
                {
                    /* Clear the interrupt event flag. */
                    flag = 0;

                    /* Open the system configuration menu. */
                    Menu();

                    /* Clear any pending emergency event flag. */
                    flag1 = 0;

                    /* Recheck laboratory access after menu configuration. */
                    if (Islabtime())
                    {
                        devicestatus(temp, temp1);
                    }
                    else
                    {
                        break;
                    }
                }

                /* Check for the emergency interrupt event. */
                if (flag1)
                {
                    /* Clear the emergency event flag. */
                    flag1 = 0;

                    /* Execute the emergency handling routine. */
                    extinterrupt();

                    /*
                     * Set software device-status variables to OFF.
                     * Note: This does not restore their previous states.
                     */
                    temp = 0;
                    temp1 = 0;

                    /* Check whether laboratory access is still permitted. */
                    if (Islabtime())
                    {
                        devicestatus(temp, temp1);
                    }
                    else
                    {
                        break;
                    }
                }
            }

            /******************************************************************
             * IR COMMAND PROCESSING
             ******************************************************************/

            /* Execute the received remote-control command. */
            DeviceCntrl(command, &temp, &temp1);

            /* Clear the command variable after processing. */
            command = 0;

            /* Perform the initial LCD update only once. */
            if (rtc_flag == 0)
            {
                Cmdlcd(GOTO_LINE1_POS0);
                Strlcd("              ");

                rtc_flag = 1;
            }

            /* Display the latest device status. */
            devicestatus(temp, temp1);
        }
        else
        {
            /******************************************************************
             * LABORATORY CLOSED STATE
             ******************************************************************/

            /* Turn OFF all controlled LEDs during closed hours. */
            AllLEDsOFF();

            /*
             * Display the laboratory closed message and continuously monitor
             * the RTC until the scheduled opening time.
             */
            LAB_CLOSED:

            Cmdlcd(GOTO_LINE2_POS0);
            Strlcd("Lab Closed      ");

            while (Islabtime() == 0)
            {
                /* Display the current RTC time. */
                showtime();

                /* Check whether the user requests the configuration menu. */
                if (flag)
                {
                    /* Clear the interrupt event flag. */
                    flag = 0;

                    /* Open the configuration menu. */
                    Menu();

                    /* Clear any pending emergency event flag. */
                    flag1 = 0;

                    /* Recheck the laboratory operating schedule. */
                    if (Islabtime())
                    {
                        devicestatus(temp, temp1);
                    }
                    else
                    {
                        goto LAB_CLOSED;
                    }
                }
            }

            /******************************************************************
             * LABORATORY OPENING TRANSITION
             ******************************************************************/

            /* Clear the previous LCD message. */
            Cmdlcd(CLEAR_LCD);

            /* Display the laboratory opening notification. */
            Cmdlcd(GOTO_LINE1_POS0);
            Strlcd("Lab is now open");

            delay_ms(100);
        }
    }

    /* This statement is normally unreachable in the embedded application. */
    return 0;
}
