
/******************************************************************************
 * @file    MENU.c
 * @brief   Provides the administrator configuration menu.
 *
 * @project SmartLab Guardian
 * @target  ARM7 - LPC2148
 *
 * @details This module provides a menu interface through the LCD and
 *          keypad for configuring RTC time, RTC date and laboratory
 *          operating hours.
 *
 *          Menu options:
 *          1. Update RTC time.
 *          2. Update RTC date.
 *          3. Configure laboratory operating schedule.
 *          4. Exit configuration menu.
 *
 ******************************************************************************/

/*------------------------------- Header Files -------------------------------*/

#include <LPC214x.h>
#include "headerfiles.h"
#include "keypad.h"
#include "keypaddefines.h"
#include "types.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"
#include "menu.h"
#include "delay.h"


/*------------------------ Laboratory Schedule Variables ---------------------*/

/* Default laboratory opening time: 06:00 AM */
u32 ON_HOUR = 6;
u32 ON_MIN  = 0;

/* Default laboratory closing time: 09:59 AM */
u32 OFF_HOUR = 9;
u32 OFF_MIN  = 59;


/*---------------------------- Menu Implementation ---------------------------*/

/******************************************************************************
 * @brief   Displays and manages the administrator configuration menu.
 *
 * @param   None
 * @return  None
 *
 * @details Displays available configuration options on the LCD,
 *          accepts administrator selections through the keypad and
 *          executes the corresponding configuration functions.
 *
 *          The menu continues operating until the administrator
 *          selects option 4 to exit.
 ******************************************************************************/
void Menu(void)
{
    u8 choice;

    /* Continue displaying the menu until the exit option is selected */
    while(1)
    {
        /* Clear the LCD before displaying the menu */
        Cmdlcd(CLEAR_LCD);

        /* Display the first line of menu options */
        Strlcd("1.TIME  2.DATE");

        /* Move the cursor to the second LCD line */
        Cmdlcd(GOTO_LINE2_POS0);

        /* Display the remaining menu options */
        Strlcd("3.LABTIME 4.EXT");


        /*---------------------- Read Administrator Selection ----------------*/

        /* Read the selected keypad character */
        choice = keyscan();


        /*---------------------- Option 1: Update Time -----------------------*/

        if(choice == '1')
        {
            /* Enter RTC time configuration mode */
            rtcedit();

            /* Display time update confirmation */
            Cmdlcd(CLEAR_LCD);
            Strlcd("TIME UPDATED");

            /* Display the updated RTC time */
            showtime();

            /* Allow sufficient time to view the confirmation */
            delay_ms(1000);
        }


        /*---------------------- Option 2: Update Date -----------------------*/

        else if(choice == '2')
        {
            /* Enter RTC date configuration mode */
            date1();

            /* Display date update confirmation */
            Cmdlcd(CLEAR_LCD);
            Strlcd("DATE UPDATED");

            /* Display the updated RTC date */
            displaydate();

            /* Allow sufficient time to view the confirmation */
            delay_ms(1000);
        }


        /*---------------------- Option 3: Update Lab Schedule ---------------*/

        else if(choice == '3')
        {
            /* Enter laboratory operating-time configuration mode */
            labtimeedit();

            /* Display schedule update confirmation */
            Cmdlcd(CLEAR_LCD);
            Strlcd("SCHEDULE UPDATED");

            /* Allow sufficient time to view the confirmation */
            delay_ms(500);
        }


        /*---------------------- Option 4: Exit Menu -------------------------*/

        else if(choice == '4')
        {
            /* Clear the LCD before leaving the menu */
            Cmdlcd(CLEAR_LCD);

            /* Exit the administrator configuration menu */
            break;
        }


        /*---------------------- Invalid Menu Selection ----------------------*/

        else
        {
            /* Clear the LCD and display an error message */
            Cmdlcd(CLEAR_LCD);
            Strlcd("INVALID OPTION");

            /* Display the error message temporarily */
            delay_ms(500);
        }
    }
}


/*------------------------------- End of File --------------------------------*/
