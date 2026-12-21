//macros.h
#define WRITEBYTE(WORD,STBIT,BYTE) \
WORD=((WORD&~(0xFF<<STBIT))|((BYTE)<<STBIT))
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)
