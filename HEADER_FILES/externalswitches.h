
/******************************************************************************
 * File Name    : externalswitches.h
 * Project      : SmartLab Guardian
 * Description  : Defines external interrupt configuration values and
 *                declares interrupt-related functions.
 *
 * Hardware     : LPC214x ARM7 Microcontroller
 ******************************************************************************/

#ifndef EXTERNALSWITCHES_H
#define EXTERNALSWITCHES_H

#include <LPC214x.h>

/* External interrupt initialization and handling functions. */
void Init_Interrupt(void);
void EINT3_ISR(void) __irq;
void EINT0_ISR(void) __irq;
void extinterrupt(void);

/*******************************************************************************
 * External Interrupt 0 Configuration
 *
 * LPC214x:
 *   EINT0 is available on P0.16.
 *   PINSEL1 bits 0-1 select the EINT0 function.
 ******************************************************************************/

#define EINT0_PIN_0_16       16
#define EINT0_PIN_FUNC       (2U << 0)
#define EINT0_VIC_CHNO       14

/*******************************************************************************
 * External Interrupt 3 Configuration
 *
 * LPC214x:
 *   EINT3 is available on P0.30.
 *   PINSEL1 bits 28-29 select the EINT3 function.
 ******************************************************************************/

#define EINT3_PIN_0_30       30
#define EINT3_PIN_FUNC       (2U << 28)
#define EINT3_VIC_CHNO       17

/* External switch definitions can be added here when required. */

#endif /* EXTERNALSWITCHES_H */
