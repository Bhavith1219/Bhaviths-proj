#include <LPC21xx.h>
#include "keypad.h"
#include "rtc_defines.h"
#include "lcd.h"
#include "rtc.h"
#include "stdlib.h"
#include "delay.h"
#include "define.h"
//#define       WRITENIBBLE(WORD,SBP,NIBBLE) WORD=((WORD&(~0XFF<<SBP))|(NIBBLE>>SBP))
int var=0,sum,temp;
int INT(int num)
{
  //int sum=0;
  sum=num+sum*10;
  return sum;
}
        //int var=0,sum;
void display_menu(int *hour,int *min, int *sec,int *day,int *date,int *month,int *year)
{
  int i;
        int flag=0;
             while(1)
                         {
                                 temp=2;
                                 //flag=0;
                                 var=0;
                                // delay_ms(30);

      CmdLCD(0x80);
                                 //delay_s(2);

                        StrLCD("1=H 2=M 3=S 4=DY");
                        CmdLCD(0XC0);
                        StrLCD("5=D 6=MT 7=Y 8=E");
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                        var=(ReadKeyVal()-48);
                                 switch(var)
                                 {
                                         case 1:

                        sum=0;
                                CmdLCD(0X01);
                                CmdLCD(0X80);
                                StrLCD("HOUR=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *hour=INT(var);
                        CmdLCD(0x85);
                        if(*hour<=12)
                        {
                    IntLCD(*hour);
                        }
                        else
                        {
                                CmdLCD(0x01);
                                StrLCD("Invalid");
                                CmdLCD(0xc0);
                                StrLCD("RE ENTER HOUR");
                        }

                        //      CmdLCD(0x01);

                        //delay_ms(2);
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp=0;
                        }
                }while(temp);
              break;
                                         case 2:
                                sum=0;
                                CmdLCD(0X01);
                CmdLCD(0x80);
                StrLCD("MIN=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *min=INT(var);
                        CmdLCD(0x84);
      if(*min<=59)
                        {
                    IntLCD(*min);
                        }
                        else
                        {
                                CmdLCD(0x01);
                                StrLCD("Invalid");
                                CmdLCD(0xc0);
                                StrLCD("RE ENTER MINUTES");
                        }
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp=0;
                        }
                }while(temp);



        break;

                        //else
                        //if(var==3)
                                         case 3:
                                sum=0;
                                CmdLCD(0X01);
                CmdLCD(0x80);
                StrLCD("SEC=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *sec=INT(var);
                        CmdLCD(0x84);
                if(*sec<=59)
                        {
                    IntLCD(*sec);
                        }
                        else
                        {
                                CmdLCD(0x01);
                                StrLCD("Invalid");
                                CmdLCD(0xc0);
                                StrLCD("RE ENTER SECOND");
                        }
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp=0;
                        }
                }while(temp);
        break;
                        //if(var==4)
                                         case 4:
                                sum=0;
                                CmdLCD(0X01);
                        CmdLCD(0x80);
                        StrLCD("DAY=");
                for(i=0;i<1;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                  var=(ReadKeyVal()-48);
                        *day=INT(var);
                        CmdLCD(0x84);
                IntLCD(*day);
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp=0;
                        }
                }while(temp);
        break;
                                         case 5:
                        //else
                        //if(var==5)
                        //{
                                sum=0;
                                CmdLCD(0X01);
                        CmdLCD(0x80);
                        StrLCD("DATE=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *date=INT(var);
                        CmdLCD(0x85);
                IntLCD(*date);
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp=0;
                        }
                }while(temp);
        break;
                        //if(var==6)
                        //{
                                         case 6:
                                sum=0;
                                CmdLCD(0X01);
                        CmdLCD(0x80);
                        StrLCD("MONTH=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *month=INT(var);
                        CmdLCD(0x86);
                    IntLCD(*month);
                }
do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp=0;
                        }
                }while(temp);
        break;
                //else
        //      if(var==7)
                //{
                                        // case 7:
                case 7:
    //temp = 1;     // ? initialize here
    sum = 0;

    CmdLCD(0x01);
    CmdLCD(0x80);
    StrLCD("YEAR=");

    for(i=0;i<4;i++)
    {
        WRITENIBBLE(IOPIN1,16,0);
        while(ColStat() == 1);

        var = ReadKeyVal() - 48;
        *year = INT(var);
        CmdLCD(0x85);
        IntLCD(*year);
    }

    do
    {
        var=(ReadKeyVal()-48);
        if(var==16)
                {
            temp = 0;
                }
    } while(temp);
            break;
                                             case 8: CmdLCD(0x01);flag=1;
                                                 break;
                        }
                        if(flag==1)
                        {
                        break;
                        }

                 }
        }
void medi_time(int *hour,int *min,int *sec)
{
        int i,temp2,flag2;
        CmdLCD(0x01);
        while(1)
        {
                flag2=0;
                temp2=2;
                delay_ms(30);
                CmdLCD(0x01);
        CmdLCD(0x80);
        StrLCD("1=H 2=M 3=S 4=E");
                WRITENIBBLE(IOPIN1,16,0);
        while(ColStat()==1);
                   var=(ReadKeyVal()-48);
                switch(var)
                                 {
                                         case 1:
                        sum=0;
                                CmdLCD(0X01);
                                CmdLCD(0X80);
                                StrLCD("HOUR=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *hour=INT(var);
                        CmdLCD(0x85);
                    if(*hour<=12)
                        {
                    IntLCD(*hour);
                        }
                        else
                        {
                                CmdLCD(0x01);
                                StrLCD("Invalid");
                                CmdLCD(0xc0);
                                StrLCD("RE ENTER HOUR");
                        }
                        //delay_ms(2);
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp2=0;
                        }
                }while(temp2);
              break;
                                         case 2:
                                sum=0;
                                CmdLCD(0X01);
                CmdLCD(0x80);
                StrLCD("MIN=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *min=INT(var);
                        CmdLCD(0x84);
                if(*min<=59)
                        {
                    IntLCD(*min);
                        }
                        else
                        {
                                CmdLCD(0x01);
                                StrLCD("Invalid");
                                CmdLCD(0xc0);
                                StrLCD("RE ENTER MINUTE");
                        }
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp2=0;
                        }
                }while(temp2);



        break;

                        //else
                        //if(var==3)
                                         case 3:
                                sum=0;
                                CmdLCD(0X01);
                CmdLCD(0x80);
                StrLCD("SEC=");
                for(i=0;i<2;i++)
                {
                        WRITENIBBLE(IOPIN1,16,0);
                        while(ColStat()==1);
                    var=(ReadKeyVal()-48);
                        *sec=INT(var);
                        CmdLCD(0x84);
                if(*sec<=59)
                        {
                    IntLCD(*sec);
                        }
                        else
                        {
                                CmdLCD(0x01);
                                StrLCD("Invalid");
                                CmdLCD(0xc0);
                                StrLCD("RE ENTER SECOND");
                        }
                }
                do
                {
                        if((var=(ReadKeyVal()-48))==16)
                        {
                                temp2=0;
                        }
                }while(temp2);
        break;
                 case 4:
                                                CmdLCD(0x01); flag2=1;

                                break;
                        }
                         if(flag2==1)
                         {
                                 break;
                         }


        }
        }
