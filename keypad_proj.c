#include<lpc21xx.h>
#include"define.h"
#include"lut.h"
#include"keypad.h"
void KeypadInit(void)
{
IODIR1|=((1<<R0)|(1<<R1)|(1<<R2)|(1<<R3));
}
int ColStat(void)
{
if(((IOPIN1>>C0)&0XF)==0XF)
return 1;
else
return 0;
}
char ReadKeyVal(void)
{
char rowval,colval;
IOCLR1=1<<R0;
IOSET1=((1<<R1)|(1<<R2)|(1<<R3));
if(((IOPIN1>>C0)&0XF)!=0XF)
{
rowval=0;
goto ColCheck;
}
IOCLR1=1<<R1;
IOSET1=((1<<R0)|(1<<R2)|(1<<R3));
if(((IOPIN1>>C0)&0XF)!=0XF)
{
rowval=1;
goto ColCheck;
}
IOCLR1=(1<<R2);IOSET1=((1<<R0)|(1<<R1)|(1<<R3));
if(((IOPIN1>>C0)&0XF)!=0XF)
{
rowval=2;
goto ColCheck;
}
IOCLR1=(1<<R3);IOSET1=((1<<R0)|(1<<R1)|(1<<R2));
if(((IOPIN1>>C0)&0XF)!=0XF)
{
rowval=3;
goto ColCheck;
}
ColCheck:
      if(((IOPIN1>>C0)&1)==0)
          colval=0;
          else if(((IOPIN1>>C1)&1)==0)
          colval=1;
          else if(((IOPIN1>>C2)&1)==0)
          colval=2;
          else if(((IOPIN1>>C3)&1)==0)
          colval=3;
          while(((IOPIN1>>C0)&0XF)!=0XF);
          return(LUT[rowval][colval]);
}

