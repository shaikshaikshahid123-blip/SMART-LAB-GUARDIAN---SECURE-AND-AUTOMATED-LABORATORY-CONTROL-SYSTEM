
/******************************************************************************
 * File Name    : delay.h
 * Project      : SmartLab Guardian
 * Description  : Contains function declarations for software delay routines.
 *
 * Functions:
 *   delay_us() - Generates a delay in microseconds.
 *   delay_ms() - Generates a delay in milliseconds.
 *   delay_s()  - Generates a delay in seconds.
 ******************************************************************************/

#ifndef DELAY_H
#define DELAY_H

#include "types.h"

/*******************************************************************************
 * Function Name : delay_us
 * Description   : Generates an approximate software delay in microseconds.
 * Parameters    : dlyus - Required delay in microseconds.
 * Return        : None.
 ******************************************************************************/
void delay_us(u32 dlyus);

/*******************************************************************************
 * Function Name : delay_ms
 * Description   : Generates an approximate software delay in milliseconds.
 * Parameters    : dlyms - Required delay in milliseconds.
 * Return        : None.
 ******************************************************************************/
void delay_ms(u32 dlyms);

/*******************************************************************************
 * Function Name : delay_s
 * Description   : Generates an approximate software delay in seconds.
 * Parameters    : dlys - Required delay in seconds.
 * Return        : None.
 ******************************************************************************/
void delay_s(u32 dlys);

#endif /* DELAY_H */
