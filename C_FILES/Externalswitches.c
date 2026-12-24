/*------------------------------- Header Files -------------------------------*/

#include <LPC214x.h>
#include "headerfiles.h"
#include "types.h"
#include "externalswitches.h"
#include "lcd_defines.h"


/*-------------------------- External Flag Variables -------------------------*/

/* Interrupt status flags shared with other program modules */
extern volatile int flag;
extern volatile int flag1;


/*-------------------------- Interrupt Service Routines ----------------------*/


/******************************************************************************
 * @brief   External Interrupt 0 service routine.
 *
 * @param   None
 * @return  None
 *
 * @details Sets the EINT0 interrupt flag, clears the external interrupt
 *          request and informs the VIC that interrupt servicing is complete.
 ******************************************************************************/
void EINT0_ISR(void) __irq
{
    /* Set the EINT0 interrupt notification flag */
    flag = 1;

    /* Clear the EINT0 interrupt request */
    EXTINT = (1 << 0);

    /* Signal completion of interrupt servicing to the VIC */
    VICVectAddr = 0;
}


/******************************************************************************
 * @brief   External Interrupt 3 service routine.
 *
 * @param   None
 * @return  None
 *
 * @details Sets the emergency interrupt flag, clears the EINT3 interrupt
 *          request and completes interrupt servicing.
 ******************************************************************************/
void EINT3_ISR(void) __irq
{
    /* Set the emergency interrupt notification flag */
    flag1 = 1;

    /* Clear the EINT3 interrupt request */
    EXTINT = (1 << 3);

    /* Signal completion of interrupt servicing to the VIC */
    VICVectAddr = 0;
}


/*-------------------------- Interrupt Initialization ------------------------*/


/******************************************************************************
 * @brief   Initializes external interrupts EINT0 and EINT3.
 *
 * @param   None
 * @return  None
 *
 * @details Configures the external interrupt pin functions, enables
 *          the corresponding VIC interrupt channels and assigns their
 *          interrupt service routines to VIC vector slots.
 *
 *          EINT0 : VIC channel 14.
 *          EINT3 : VIC channel 17.
 ******************************************************************************/
void Init_Interrupt(void)
{
    /*---------------- Configure EINT0 Pin Function ----------------*/

    /* Clear the pin function selection bits */
    PINSEL0 &= ~(3 << 2);

    /* Configure the corresponding pins as EINT0 */
    PINSEL0 |= (0x0000000C);


    /*---------------- Configure EINT3 Pin Function ----------------*/

    /* Clear the EINT3 pin function selection bits */
    PINSEL1 &= ~(3 << 28);

    /* Configure the corresponding pin as EINT3 */
    PINSEL1 |= (2 << 28);


    /*---------------- Configure VIC Interrupts --------------------*/

    /* Enable EINT0 and EINT3 interrupt channels */
    VICIntEnable |= (1 << 14) | (1 << 17);


    /* Assign EINT0 ISR to VIC vector slot 0 */
    VICVectCntl0 = (1 << 5) | 14;

    /* Load the EINT0 ISR address into vector slot 0 */
    VICVectAddr0 = (unsigned)EINT0_ISR;


    /* Assign EINT3 ISR to VIC vector slot 1 */
    VICVectCntl1 = (1 << 5) | 17;

    /* Load the EINT3 ISR address into vector slot 1 */
    VICVectAddr1 = (unsigned)EINT3_ISR;


    /*---------------- Configure Interrupt Trigger Mode -------------*/

    /* Configure EINT0 and EINT3 as edge-triggered interrupts */
    EXTMODE |= (1 << 0) | (1 << 3);

    /* Default interrupt polarity is falling edge */
}


/*-------------------------- Emergency Control -------------------------------*/


/******************************************************************************
 * @brief   Executes the emergency shutdown operation.
 *
 * @param   None
 * @return  None
 *
 * @details Displays an emergency warning on the LCD, activates the buzzer,
 *          switches OFF LED1 and LED2, and displays the current laboratory
 *          access status after the emergency delay.
 ******************************************************************************/
void extinterrupt(void)
{
    /* Clear the LCD before displaying the emergency warning */
    Cmdlcd(CLEAR_LCD);

    /* Display emergency alert message */
    Strlcd("EMERGENCY ALERT");

    /* Move LCD cursor to the second line */
    Cmdlcd(GOTO_LINE2_POS0);

    /* Display emergency shutdown instruction */
    Strlcd("TURN OFF ALL");


    /*---------------- Activate Emergency Buzzer --------------------*/

    /* Switch ON the emergency buzzer */
    IOSET1 = BUZZER;


    /*---------------- Switch OFF Controlled Devices ----------------*/

    /* Switch OFF LED1 */
    IOCLR1 = LED1;

    /* Switch OFF LED2 */
    IOCLR1 = LED2;


    /* Maintain the emergency alert for three seconds */
    delay_ms(3000);


    /*---------------- Display Laboratory Status --------------------*/

    /* Check whether the current time is within laboratory hours */
    if(!(Islabtime()))
    {
        /* Display laboratory closed status */
        Cmdlcd(GOTO_LINE1_POS0);
        Strlcd("lab closed      ");
    }
    else
    {
        /* Display laboratory open status */
        Cmdlcd(GOTO_LINE2_POS0);
        Strlcd("Lab is opened   ");
    }


    /*---------------- Deactivate Emergency Buzzer -------------------*/

    /* Switch OFF the emergency buzzer */
    IOCLR1 = BUZZER;
}


/*------------------------------- End of File --------------------------------*/
