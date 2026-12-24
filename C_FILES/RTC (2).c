/******************************************************************************
 * File Name    : REAL TIME CLOCK.c
 * Project      : SmartLab Guardian
 * Description  : Provides RTC initialization, time/date configuration,
 *                laboratory operating-hour validation and LCD display.
 *
 * Functions:
 *   initRTC()       - Initializes and enables the RTC.
 *   Islabtime()     - Checks whether the laboratory is within scheduled hours.
 *   showtime()      - Displays the current time on the LCD.
 *   RTC_SetTime()   - Sets the RTC time after validating the input.
 *   RTC_SetDate()   - Sets the RTC date after validating the input.
 *   displaydate()   - Displays the current date on the LCD.
 *   labtimecheck()  - Displays the laboratory open status.
 ******************************************************************************/

#include "headerfiles.h"
#include "rtc.h"

/* Day-of-week lookup table: index 0 = Sunday, index 6 = Saturday. */
u8 day[][4] =
{
    "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"
};

/*******************************************************************************
 * Function Name : initRTC
 * Description   : Initializes the Real-Time Clock and enables its operation.
 *
 * Parameters    : None
 * Return        : None
 ******************************************************************************/
void initRTC(void)
{
    /* Check whether the RTC is currently disabled. */
    if ((CCR & 0x01) == 0)
    {
        /*
         * Enable the RTC using CLKEN (bit 0).
         * Select the external RTC clock source using CLKSRC (bit 4).
         */

        CCR = (1 << 0) | (1 << 4);

        /*
         * Initialize the RTC registers with default values.
         * These values are written only when the RTC is disabled.
         */
        HOUR  = 10;
        MIN   = 59;
        SEC   = 30;

        DOM   = 31;
        DOW   = 4;
        MONTH = 11;
        YEAR  = 2026;
    }
    else
    {
        /* Ensure that the external RTC clock source is selected. */
        CCR |= (1 << 4);
    }
}

/*******************************************************************************
 * Function Name : Islabtime
 * Description   : Determines whether the current RTC time falls within the
 *                 configured laboratory operating schedule.
 *
 * Parameters    : None
 * Return        : 1 - Current time is within laboratory operating hours.
 *                 0 - Current time is outside laboratory operating hours.
 *
 * Note          : Supports both normal and overnight operating schedules.
 ******************************************************************************/
u32 Islabtime(void)
{
    u32 currentTime;
    u32 startTime;
    u32 stopTime;

    /* Convert the current RTC time into minutes from midnight. */
    currentTime = (HOUR * 60) + MIN;

    /* Convert the configured start and stop times into minutes. */
    startTime = (ON_HOUR * 60) + ON_MIN;
    stopTime  = (OFF_HOUR * 60) + OFF_MIN;

    /* Check a schedule that starts and ends on the same day. */
    if (startTime < stopTime)
    {
        if ((currentTime >= startTime) && (currentTime < stopTime))
        {
            return 1;
        }
    }
    /* Check a schedule that continues across midnight. */
    else if (startTime > stopTime)
    {
        if ((currentTime >= startTime) || (currentTime < stopTime))
        {
            return 1;
        }
    }

    /* The current time is outside the configured schedule. */
    return 0;
}

/*******************************************************************************
 * Function Name : showtime
 * Description   : Displays the current RTC time in HH:MM:SS format.
 *
 * Parameters    : None
 * Return        : None
 ******************************************************************************/
void showtime(void)
{
    /* Position the LCD cursor at the beginning of the first line. */
    Cmdlcd(GOTO_LINE1_POS0);

    /* Display hours. */
    Charlcd((HOUR / 10) + '0');
    Charlcd((HOUR % 10) + '0');

    Charlcd(':');

    /* Display minutes. */
    Charlcd((MIN / 10) + '0');
    Charlcd((MIN % 10) + '0');

    Charlcd(':');

    /* Display seconds. */
    Charlcd((SEC / 10) + '0');
    Charlcd((SEC % 10) + '0');

    /* Clear any remaining characters on the LCD line. */
    Strlcd("        ");
}

/*******************************************************************************
 * Function Name : RTC_SetTime
 * Description   : Updates the RTC time after validating the input values.
 *
 * Parameters    : hour   - Hour value (0 to 23).
 *                 minute - Minute value (0 to 59).
 *                 second - Second value (0 to 59).
 *
 * Return        : None
 ******************************************************************************/
void RTC_SetTime(u32 hour, u32 minute, u32 second)
{
    /* Validate the supplied time values before updating RTC registers. */
    if ((hour < 24) && (minute < 60) && (second < 60))
    {
        SEC  = second;
        MIN  = minute;
        HOUR = hour;
    }
}

/*******************************************************************************
 * Function Name : RTC_SetDate
 * Description   : Updates the RTC date after validating the input values.
 *
 * Parameters    : date  - Day of the month (1 to 31).
 *                 month - Month value (1 to 12).
 *                 year  - Year value (2000 to 2099).
 *                 day   - Day of the week (0 to 6).
 *
 * Return        : None
 ******************************************************************************/
void RTC_SetDate(u32 date, u32 month, u32 year, u32 day)
{
    /* Validate the basic date fields before updating RTC registers. */
    if ((date >= 1) && (date <= 31) &&
        (month >= 1) && (month <= 12) &&
        (year >= 2000) && (year <= 2099) &&
        (day <= 6))
    {
        DOM   = date;
        MONTH = month;
        YEAR  = year;
        DOW   = day;
    }
}

/*******************************************************************************
 * Function Name : displaydate
 * Description   : Displays the current RTC date in DD-MM-YYYY format.
 *
 * Parameters    : None
 * Return        : None
 ******************************************************************************/
void displaydate(void)
{
    /* Display day of the month. */
    Charlcd((DOM / 10) + '0');
    Charlcd((DOM % 10) + '0');

    Charlcd('-');

    /* Display month. */
    Charlcd((MONTH / 10) + '0');
    Charlcd((MONTH % 10) + '0');

    Charlcd('-');

    /* Display the four-digit year. */
    Charlcd((YEAR / 1000) + '0');
    Charlcd(((YEAR / 100) % 10) + '0');
    Charlcd(((YEAR / 10) % 10) + '0');
    Charlcd((YEAR % 10) + '0');
}

/*******************************************************************************
 * Function Name : labtimecheck
 * Description   : Checks the laboratory schedule and displays the current
 *                 laboratory access status on the LCD.
 *
 * Parameters    : None
 * Return        : None
 ******************************************************************************/
void labtimecheck(void)
{
    /* Check whether the current time is within the allowed schedule. */
    if (Islabtime())
    {
        /* Display the laboratory open status. */
        Cmdlcd(CLEAR_LCD);
        Cmdlcd(GOTO_LINE1_POS0);
        Strlcd("lab open");

        delay_ms(1000);

        /* Clear the LCD after displaying the status. */
        Cmdlcd(CLEAR_LCD);
    }
}
