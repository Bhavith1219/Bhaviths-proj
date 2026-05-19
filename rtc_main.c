#include <LPC24xx.h>
#include "keypad.h"
#include "rtc_defines.h"
#include "lcd.h"
#include "rtc.h"
#include "main.h"

#define SW1 3
#define SW2 4
#define BUZZER 17
#define LED 16

int main()
{
        int flag1=0,temp2;
        int hour=0,min=0,sec=0,i,day=0,date=0,month=0,year=0;
        int M_hr,M_min,M_sec;

         InitLCD();
         RTC_Init();
         KeypadInit();
         IODIR0|=(1<<BUZZER)|(1<<LED);
         IODIR0&=~(1<<SW1);
         IODIR0&=~(1<<SW2);

        while(1)
        {

             int flag=0;
                 temp2=0;

           GetRTCTimeInfo(&hour,&min,&sec);
                DisplayRTCTime(hour,min,sec);
                GetRTCDateInfo(&date,&month,&year);
                DisplayRTCDate(date,month,year);
                GetRTCDay(&day);
                DisplayRTCDay(day);

                  if(((IOPIN0>>SW1)&1)==0)
                  {
                  while(((IOPIN0>>SW1)&1)==0);
                          while(1)
                          {
                CmdLCD(0x01);
                CmdLCD(0x80);
                StrLCD("1=RTCINFO 3=EXIT");
                CmdLCD(0xc0);
                StrLCD("2=MEDI_TIME");

                WRITENIBBLE(IOPIN1,16,0);
          while(ColStat()==1);
                var=(ReadKeyVal()-48);
           switch(var)
                 {
                         case 1 : display_menu(&hour,&min,&sec,&day,&date,&month,&year);
                                           SetRTCTimeInfo(hour,min,sec);
                           SetRTCDateInfo(date,month,year);
                           SetRTCDay(day);
                                   break;
                         case 2 : medi_time(&M_hr,&M_min,&M_sec);
                                   break;
                         case 3 : flag=1;temp2=1;break;
                }
                  if(flag==1)
                        {
                                break;
                        }

}
}


/*SetRTCTimeInfo(hour,min,sec);
          SetRTCDateInfo(date,month,year);
          SetRTCDay(day);
          CmdLCD(0x01);*/
   if(temp2==1)
   {
   CmdLCD(0x01);
    while(1)
          {
                int temp=0;
    // Get and display the current time on LCD
                        if((M_hr==hour)&&(M_min==min)&&(M_sec==sec))
                        {
                                CmdLCD(0x01);
                                CmdLCD(0x80);
                                StrLCD("TAKE MEDICINE...");
                                for(i=0;i<60;i++)
                                {
                                        if(((IOPIN0>>SW2)&1)==0)
                                        {
                                            // delay_ms(100);
                                                while(((IOPIN0>>SW2)&1)==0);
                                                flag1=1;
                                                break;
                                        }
                                        IOSET0=(1<<BUZZER);
                                        delay_s(1);
                                        IOPIN0=IOPIN0&(~(1<<BUZZER));
                                }
                                if(flag1==0)
                                {
                                        CmdLCD(0x01);
                                        CmdLCD(0x80);
                                        StrLCD("MED INTAKE FAIL");
                                        delay_s(3);
                                        CmdLCD(0x01);
                                        IOSET0=(1<<LED);
                                        delay_s(5);
                                        temp=1;
                                }
                                else
                                {
                                CmdLCD(0x01);
                                CmdLCD(0X80);
                                StrLCD("MED TAKEN..");
                                delay_s(5);
                                CmdLCD(0x01);
                                temp=1;
                                }
                        }
                        if(temp==1)
                        {
                        break;
                        }
                        GetRTCTimeInfo(&hour,&min,&sec);
                DisplayRTCTime(hour,min,sec);
                GetRTCDateInfo(&date,&month,&year);
                DisplayRTCDate(date,month,year);
                GetRTCDay(&day);
                DisplayRTCDay(day);
  }
  }
