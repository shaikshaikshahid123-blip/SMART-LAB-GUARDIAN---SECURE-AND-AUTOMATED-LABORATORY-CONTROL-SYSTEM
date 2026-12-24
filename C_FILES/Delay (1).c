


/*------------------------------- Header Files -------------------------------*/

#include "types.h"

/*---------------------------- Function Definitions --------------------------*/

void delay_us(u32 dlyus)
{
    /* Generate the required number of delay loop iterations */
    for(dlyus *= 12; dlyus > 0; dlyus--)
    {
        /* Software delay loop */
    }
}


void delay_ms(u32 dlyms)
{
    /* Repeat the microsecond delay for every millisecond */
    for(; dlyms > 0; dlyms--)
    {
        delay_us(1000);
    }
}



void delay_s(u32 dlys)
{
    /* Repeat the millisecond delay for every second */
    for(; dlys > 0; dlys--)
    {
        delay_ms(1000);
    }
}

/*------------------------------- End of File --------------------------------*/




