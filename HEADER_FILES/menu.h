/******************************************************************************
 * File Name    : menu.h
 * Project      : SMARTLAB GUARDIAN
 * Description  : Function prototype and external schedule declarations
 *                for the menu module.
 * Target MCU   : LPC2148 (ARM7)
 ******************************************************************************/

#ifndef MENU_H
#define MENU_H

#include "types.h"

/*===========================================================================
 * Global Schedule Variables
 *
 * These variables are defined in MENU.c and shared with other modules.
 *===========================================================================*/

/* Laboratory opening time */
extern u32 ON_HOUR;
extern u32 ON_MIN;

/* Laboratory closing time */
extern u32 OFF_HOUR;
extern u32 OFF_MIN;

/*===========================================================================
 * Function Prototype
 *===========================================================================*/

/*
 * Function Name : Menu
 * Description   : Displays and handles the SmartLab Guardian menu.
 * Parameters    : None
 * Return        : None
 */
void Menu(void);

#endif /* MENU_H */
