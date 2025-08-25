/*
 * File:   washingmachine.c
 * Author: Asus
 *
 * Created on 25 July, 2025, 2:37 PM
 */
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

#include <xc.h>
int p,q,j,t,count,stop_flag;
char w[20]="POWERON";
char f[20]="SELECT FEATURE";
char l[20]="LOW SPEED";
char h[20]="HIGH SPEED";
char m[20]="MEDIUM SPEED";
char off[20]="POWER OFF";
void delay(unsigned int a)
{
    while(a--);
}
void enable()
{
    RE1=1;
    delay(50);
    RE1=0;
    delay(50);
}
void preset(char rs,char val)
{
    RE0=rs;
    PORTD=val;
    enable();
}
void display(char *x)
{
    for(int i=0;x[i]!='\0';i++)
    {
        preset(1,x[i]);
    }
}
void timer(int t)
{
    int count=t*18;
    while(count)
    {
        if(RA3==1)
        {
            stop_flag=1;
            break;
           
        }
        if(T0IF==1)
    {
       count--;
       
       T0IF=0;
       TMR0=39;
        }
    }
    if(stop_flag==1)
    {
          preset(0,0x01);
          preset(0,0x80);
          display(off);
          PORTB=0x00;
          q=0;
          p=0;
          stop_flag=0;
    }
}
void main(void) {
    PORTA=PORTB=PORTD=PORTE=0X00;
    TRISA=0X0F;
    TRISB=TRISD=TRISE=0X00;
    ANSEL=ANSELH=0X00;
    TMR0=39;
    OPTION_REG=0X87;
    GIE=1;
    preset(0,0x38);
    preset(0,0x0e);
    preset(0,0x80);
    while(1)
    {
    if(RA0==1)
      {
       p=1;  
       preset(0,0x01);
       preset(0,0x80);
       display(w); 
       timer(2);
       preset(0,0x01);
       preset(0,0x80);
       display(f);
       timer(2);
       
       while(RA0==1); 
       }
          if(RA2==1)
          {
              if(p==1)
              {
              q++;
              }
              while(RA2==1);
             }
              if(RA1==1)
              {
              if(q==1)
               {
              preset(0,0x01);
              preset(0,0x80);
              display(l);
              RB0=1;RB1=0;
              timer(5);
              RB0=0;RB1=1;
              timer(5);
              preset(0,0x01);
              RB0=0;RB1=0;
              q=0;
              preset(0,0x80);
              display(f);
              if(RA3==1)
              {
                preset(0,0x01); 
                preset(0,0x80);
                display(off);
                
              }
           }
              if(q==2)
              {
              preset(0,0x01);
              preset(0,0x80);
              display(m);
              RB0=1;RB1=0;
              timer(4);
              RB0=0;RB1=1;
              timer(3);
              preset(0,0x01);
              RB0=0;RB1=0;
              q=0;
              preset(0,0x80);
              display(f);
              if(RA3==1)
              {
                preset(0,0x01); 
                preset(0,0x80);
                display(off);
               
              }
              }
              if(q==3)
              {
              preset(0,0x01);    
              preset(0,0x80);
              display(h);
              RB0=1;RB1=0;
              timer(2);
              RB0=0;RB1=1;
              timer(1);
              preset(0,0x01);
              RB0=0;RB1=0;
              q=0;
              preset(0,0x80);
              display(f);
              if(RA3==1)
              {
                preset(0,0x01); 
                preset(0,0x80);
                display(off);
                
                 }
              }
              while(RA1==1);
              }
    
           }
       }
    

