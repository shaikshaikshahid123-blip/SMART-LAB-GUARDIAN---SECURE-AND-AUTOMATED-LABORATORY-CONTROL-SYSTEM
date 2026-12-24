/******************************************************************************
 * File Name    : rtc.h
 * Project      : SMARTLAB GUARDIAN
 * Description  : RTC function prototypes and clock configuration macros.
 * Target MCU   : LPC2148 (ARM7)
 ******************************************************************************/

#ifndef RTC_H
#define RTC_H

#include "types.h"

/*===========================================================================
 * RTC Function Prototypes
 *===========================================================================*/

/*
 * Function Name : initRTC
 * Description   : Initializes the Real-Time Clock peripheral.
 * Parameters    : None
 * Return        : None
 */
void initRTC(void);

/*
 * Function Name : Islabtime
 * Description   : Checks whether the current RTC time is within the
 *                 configured laboratory operating schedule.
 * Parameters    : None
 * Return        : 1 - Laboratory operating time.
 *                 0 - Laboratory closed.
 */
u32 Islabtime(void);

/*
 * Function Name : labtimecheck
 * Description   : Checks and displays the laboratory operating status.
 */
void labtimecheck(void);

/*
 * Function Name : showtime
 * Description   : Displays the current RTC time on the LCD.
 */
void showtime(void);

/*
 * Function Name : displaydate
 * Description   : Displays the current RTC date on the LCD.
 */
void displaydate(void);

/*
 * Function Name : rtcedit
 * Description   : Allows the user to modify the RTC time.
 */
void rtcedit(void);

/*
 * Function Name : date1
 * Description   : Allows the user to modify the RTC date.
 */
void date1(void);

/*
 * Function Name : labtimeedit
 * Description   : Allows the user to modify laboratory opening
 *                 and closing times.
 */
void labtimeedit(void);

/*
 * Function Name : RTC_SetDate
 * Description   : Sets the RTC date.
 * Parameters    : Date, Month, Year, Day.
 */
void RTC_SetDate(u32 date, u32 month, u32 year, u32 day);

/*
 * Function Name : RTC_SetTime
 * Description   : Sets the RTC time.
 * Parameters    : Hour, Minute, Second.
 */
void RTC_SetTime(u32 hour, u32 minute, u32 second);


/*===========================================================================
 * RTC CLOCK CONFIGURATION
 *===========================================================================*/

/* External oscillator frequency: 12 MHz */
#define FOSC             12000000U

/* CPU operating frequency: 12 MHz x 5 = 60 MHz */
#define CCLK             (FOSC * 5U)

/* Peripheral operating frequency: 60 MHz / 4 = 15 MHz */
#define PCLK             (CCLK / 4U)

/*
 * Integer prescaler value.
 * Converts the peripheral clock frequency to the RTC clock frequency
 * of approximately 32.768 kHz.
 */
#define PRE_INT_FREQ     ((PCLK / 32768U) - 1U)

/*
 * Fractional prescaler value.
 * Provides the remaining fractional adjustment required for
 * the RTC clock frequency.
 */
#define PRE_FRAC_FREQ    (PCLK - ((PRE_INT_FREQ + 1U) * 32768U))

#endif /* RTC_H */
