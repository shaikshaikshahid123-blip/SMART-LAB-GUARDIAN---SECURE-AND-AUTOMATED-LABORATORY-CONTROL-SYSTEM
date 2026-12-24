
/******************************************************************************
 * File Name    : device_control.h
 * Project      : SmartLab Guardian
 * Description  : Contains function declarations for LED initialization,
 *                device control and laboratory device status display.
 ******************************************************************************/

#ifndef DEVICE_CONTROL_H
#define DEVICE_CONTROL_H

#include "types.h"

/*******************************************************************************
 * Function Name : initLED
 * Description   : Configures LED and buzzer GPIO pins and initializes
 *                 their output states.
 * Parameters    : None.
 * Return        : None.
 ******************************************************************************/
void initLED(void);

/*******************************************************************************
 * Function Name : AllLEDsOFF
 * Description   : Switches OFF all controlled LEDs.
 * Parameters    : None.
 * Return        : None.
 ******************************************************************************/
void AllLEDsOFF(void);

/*******************************************************************************
 * Function Name : AllLEDsON
 * Description   : Switches ON all controlled LEDs.
 * Parameters    : None.
 * Return        : None.
 ******************************************************************************/
void AllLEDsON(void);

/*******************************************************************************
 * Function Name : LEDControl
 * Description   : Controls an LED according to the supplied control value.
 * Parameters    : u8 - LED control command.
 * Return        : int - Status or result of the LED control operation.
 ******************************************************************************/
int LEDControl(u8);

/*******************************************************************************
 * Function Name : DeviceCntrl
 * Description   : Processes remote-control commands and updates the
 *                 corresponding device states.
 * Parameters    : command - Received device control command.
 *                 temp    - Pointer to the first device status variable.
 *                 temp1   - Pointer to the second device status variable.
 * Return        : None.
 ******************************************************************************/
void DeviceCntrl(u32, u32 *, u32 *);

/*******************************************************************************
 * Function Name : devicestatus
 * Description   : Displays the current status of the controlled devices
 *                 on the LCD.
 * Parameters    : temp  - Status of the first device.
 *                 temp1 - Status of the second device.
 * Return        : None.
 ******************************************************************************/
void devicestatus(u32, u32);

#endif /* DEVICE_CONTROL_H */
