#define LCD_data 8//p0.0-p0.7 are lcd data lines
#define RS 5//RS->P0.8
#define RW 7//RW->p0.9
#define EN 6
#define SETBIT(WORD,BP) WORD|=(1<<BP)
#define CLRBIT(WORD,BP) WORD&=~(1<<BP)
#define CPLBIT(WORD,BP) WORD^=(1<<BP)
#define WRITEBIT(WORD,BP,BIT) WORD=((WORD&~(1<<BP))|(BIT<<BP))
#define WRITENIBBLE(WORD,SBP,NIBBLE) WORD=(((WORD&~(0XF<<SBP)))|(NIBBLE<<SBP))
#define WRITEBYTE(WORD,SBP,BYTE) WORD=WORD&(~(0XFF<<SBP))|(BYTE<<SBP)
#define WRITEHWORD(WORD,SBP,HWORD)
//KEYPAD DEFINES....
#define R0 16
#define R1 17
#define R2 18
#define R3 19
#define C0 20
#define C1 21
#define C2 22
#define C3 23
