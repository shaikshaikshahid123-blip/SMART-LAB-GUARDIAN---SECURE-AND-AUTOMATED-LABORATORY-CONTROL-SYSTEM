
/******************************************************************************
 * File Name    : rtc_edit.c
 * Project      : SmartLab Guardian
 * Description  : Provides user-interface functions for editing RTC time,
 *                calendar date and laboratory operating schedule.
 *
 * Functions:
 *   rtcedit()     - Edits the current RTC time.
 *   date1()       - Edits the current RTC date.
 *   labtimeedit() - Configures laboratory opening and closing times.
 ******************************************************************************/

#include "types.h"
#include "headerfiles.h"
#include "rtc.h"

/*******************************************************************************
 * Function Name : rtcedit
 * Description   : Allows the user to modify RTC hours, minutes and seconds.
 ******************************************************************************/
void rtcedit(void)
{
    u32 choice;
    u32 hour;
    u32 minute;
    u32 second;

    while (1)
    {
        /* Display the RTC time-editing menu. */
        Cmdlcd(CLEAR_LCD);
        Strlcd("1.HOUR  2.MIN");

        Cmdlcd(GOTO_LINE2_POS0);
        Strlcd("3.SEC  4.EXT");

        choice = keyscan();

        if (choice == '1')
        {
            /* Read and validate the hour value. */
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("ENTER HOUR");

                hour = ReadNum();

                if (hour < 24)
                {
                    HOUR = hour;
                    break;
                }

                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID HOUR");
                delay_ms(500);
            }
        }
        else if (choice == '2')
        {
            /* Read and validate the minute value. */
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("ENTER MINUTE");

                minute = ReadNum();

                if (minute < 60)
                {
                    MIN = minute;
                    break;
                }

                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID MINUTE");
                delay_ms(500);
            }
        }
        else if (choice == '3')
        {
            /* Read and validate the second value. */
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("ENTER SECOND");

                second = ReadNum();

                if (second < 60)
                {
                    SEC = second;
                    break;
                }

                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID SECOND");
                delay_ms(500);
            }
        }
        else if (choice == '4')
        {
            /* Return to the previous menu. */
            return;
        }
        else
        {
            /* Handle an unsupported menu selection. */
            Cmdlcd(CLEAR_LCD);
            Strlcd("INVALID OPTION");
            delay_ms(500);
        }
    }
}

/*******************************************************************************
 * Function Name : date1
 * Description   : Allows the user to modify the RTC date, month and year.
 *
 * Note          : This performs basic range validation. It does not yet check
 *                 the number of days in each month or leap years.
 ******************************************************************************/
void date1(void)
{
    u32 date;
    u32 month;
    u32 year;
    u32 choice;

    while (1)
    {
        /* Display the calendar-editing menu. */
        Cmdlcd(CLEAR_LCD);
        Strlcd("1.DATE 2.MONTH");

        Cmdlcd(GOTO_LINE2_POS0);
        Strlcd("3.YEAR  4.EXT");

        choice = keyscan();

        if (choice == '1')
        {
            /* Read and validate the day of the month. */
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("ENTER DATE");

                date = ReadNum();

                if ((date >= 1) && (date <= 31))
                {
                    DOM = date;
                    break;
                }

                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID DATE");
                delay_ms(500);
            }
        }
        else if (choice == '2')
        {
            /* Read and validate the month. */
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("ENTER MONTH");

                month = ReadNum();

                if ((month >= 1) && (month <= 12))
                {
                    MONTH = month;
                    break;
                }

                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID MONTH");
                delay_ms(500);
            }
        }
        else if (choice == '3')
        {
            /* Read and validate the calendar year. */
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("ENTER YEAR");

                year = ReadNum();

                if ((year >= 2000) && (year <= 2099))
                {
                    YEAR = year;
                    break;
                }

                Cmdlcd(CLEAR_LCD);
                Strlcd("INVALID YEAR");
                delay_ms(500);
            }
        }
        else if (choice == '4')
        {
            /* Return to the previous menu. */
            return;
        }
        else
        {
            /* Handle an unsupported menu selection. */
            Cmdlcd(CLEAR_LCD);
            Strlcd("INVALID OPTION");
            delay_ms(500);
        }
    }
}

/*******************************************************************************
 * Function Name : labtimeedit
 * Description   : Allows the administrator to configure laboratory opening
 *                 and closing hours and minutes.
 *
 * Note          : The schedule is evaluated by Islabtime() using hours and
 *                 minutes. Seconds are therefore not required here.
 ******************************************************************************/
void labtimeedit(void)
{
    u32 choice;
    u32 timeChoice;
    u32 value;

    while (1)
    {
        /* Display the laboratory schedule menu. */
        Cmdlcd(CLEAR_LCD);
        Strlcd("1.ON TIME");

        Cmdlcd(GOTO_LINE2_POS0);
        Strlcd("2.OFF TIME 3.EXT");

        choice = keyscan();
        delay_ms(100);

        /* Configure laboratory opening time. */
        if (choice == '1')
        {
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("1.HOUR 2.MIN");

                Cmdlcd(GOTO_LINE2_POS0);
                Strlcd("3.EXT");

                timeChoice = keyscan();
                delay_ms(100);

                if (timeChoice == '1')
                {
                    /* Read and validate opening hour. */
                    while (1)
                    {
                        Cmdlcd(CLEAR_LCD);
                        Strlcd("ENTER ON HOUR");

                        value = ReadNum();

                        if (value < 24)
                        {
                            ON_HOUR = value;
                            break;
                        }

                        Cmdlcd(CLEAR_LCD);
                        Strlcd("INVALID HOUR");
                        delay_ms(500);
                    }
                }
                else if (timeChoice == '2')
                {
                    /* Read and validate opening minute. */
                    while (1)
                    {
                        Cmdlcd(CLEAR_LCD);
                        Strlcd("ENTER ON MIN");

                        value = ReadNum();

                        if (value < 60)
                        {
                            ON_MIN = value;
                            break;
                        }

                        Cmdlcd(CLEAR_LCD);
                        Strlcd("INVALID MINUTE");
                        delay_ms(500);
                    }
                }
                else if (timeChoice == '3')
                {
                    break;
                }
                else
                {
                    Cmdlcd(CLEAR_LCD);
                    Strlcd("INVALID OPTION");
                    delay_ms(500);
                }
            }
        }

        /* Configure laboratory closing time. */
        else if (choice == '2')
        {
            while (1)
            {
                Cmdlcd(CLEAR_LCD);
                Strlcd("1.HOUR 2.MIN");

                Cmdlcd(GOTO_LINE2_POS0);
                Strlcd("3.EXT");

                timeChoice = keyscan();
                delay_ms(100);

                if (timeChoice == '1')
                {
                    /* Read and validate closing hour. */
                    while (1)
                    {
                        Cmdlcd(CLEAR_LCD);
                        Strlcd("ENTER OFF HOUR");

                        value = ReadNum();

                        if (value < 24)
                        {
                            OFF_HOUR = value;
                            break;
                        }

                        Cmdlcd(CLEAR_LCD);
                        Strlcd("INVALID HOUR");
                        delay_ms(500);
                    }
                }
                else if (timeChoice == '2')
                {
                    /* Read and validate closing minute. */
                    while (1)
                    {
                        Cmdlcd(CLEAR_LCD);
                        Strlcd("ENTER OFF MIN");

                        value = ReadNum();

                        if (value < 60)
                        {
                            OFF_MIN = value;
                            break;
                        }

                        Cmdlcd(CLEAR_LCD);
                        Strlcd("INVALID MINUTE");
                        delay_ms(500);
                    }
                }
                else if (timeChoice == '3')
                {
                    break;
                }
                else
                {
                    Cmdlcd(CLEAR_LCD);
                    Strlcd("INVALID OPTION");
                    delay_ms(500);
                }
            }
        }
        else if (choice == '3')
        {
            /* Exit the laboratory schedule editor. */
            break;
        }
        else
        {
            /* Handle an unsupported menu selection. */
            Cmdlcd(CLEAR_LCD);
            Strlcd("INVALID OPTION");
            delay_ms(500);
        }
    }
}
