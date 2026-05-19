#include <LPC21xx.H>


#include "type.h"

#include "lcd.h"

#include "rtc_defines.h"
#include "rtc.h"


#define FOSC 12000000

#define CCLK (5*FOSC)

#define PCLK (CCLK/4)

//#define PREINT_VAL  (int)((PCLK / 32768) - 1)

//#define PREFRAC_VAL (PCLK - ((PREINT_VAL + 1) * 32768))


void RTC_Init(void);


#define CPU_LPC2148


s8 week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};


int main()

{

        RTC_Init();

        InitLCD();

        HOUR = 10;

        MIN = 35;

        SEC = 0;

        DOM = 10;

        MONTH = 12;

        YEAR = 2025;

        DOW = 3;



        while(1)

        {

                CmdLCD(0x80);

                CharLCD((HOUR/10)+48);

                CharLCD((HOUR%10)+48);

                CharLCD(':');

                CharLCD((MIN/10)+0x30);

                CharLCD((MIN%10)+0x30);

                CharLCD(':');

                CharLCD((SEC/10)+'0');

                CharLCD((SEC%10)+'0');



                CmdLCD(0x8A);

                StrLCD(week[DOW]);



                CmdLCD(0xc0);

                CharLCD((DOM/10)+48);

                CharLCD((DOM%10)+48);

                CharLCD('/');

                CharLCD((MONTH/10)+0x30);

                CharLCD((MONTH%10)+0x30);

                CharLCD('/');

                IntLCD(YEAR);

        }

}

void RTC_Init()

{

        //reset the clock tick counter

        CCR = 1<<1;

#ifndef CPU_LPC2148

        //confighre the prescalar registers for 1 sec tick rate

        PREINT = PREINT_VAL;

        PREFRAC = PREFRAC_VAL;

        //enable the clock

        CCR = 1<<0;

#else

        CCR = (1<<0) | (1<<4);

#endif

}
