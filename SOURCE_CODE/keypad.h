//keypad.h
#include "types.h"
void initkpm(void);
int colscan(void);
u8 rowcheck(void);
u8 colcheck(void);
u8 keyscan(void);
u32 ReadNum(void);
void Readnum2(u32 *,u8 *);
u32 password(u32 );
