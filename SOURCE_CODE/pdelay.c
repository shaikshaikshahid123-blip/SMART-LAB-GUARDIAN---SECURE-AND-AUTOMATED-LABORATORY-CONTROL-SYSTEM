//delay.c
#include "types.h"
void delay_us(u32 dlyus)
{
 for(dlyus*=12;dlyus>0;dlyus--);
}
void delay_ms(u32 dlyms)
{
for(;dlyms>0;dlyms--)
	delay_us(1000);
}
void delay_s(u32 dlys)
{
for(;dlys>0;dlys--)
	delay_ms(1000);
}



