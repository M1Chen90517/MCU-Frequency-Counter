#include <reg51.h>
#include <absacc.h>
typedef unsigned char byte;
byte code glyph[]={192,249,164,176,153,146,130,248,128,144,255,191};
byte code digit[]={223,239,247,251,253,254};
volatile byte wraps,ready,hi,lo;
volatile unsigned int ticks;
byte screen[6]={10,10,10,10,10,0};
void overflow(void) interrupt 3 {
    ++wraps;
}
void gate(void) interrupt 1 {
    if(++ticks==4000){
        TR1=0;
        TR0=0;
        if(TF1){TF1=0; ++wraps;}
        hi=TH1;
        lo=TL1;
        ready=1;
    }
}
void start(void){
    ticks=0;wraps=0;ready=0;
    TH1=0;TL1=0;
    TH0=6;TL0=6;
    TF0=0;TF1=0;
    TR0=1;TR1=1;
}
unsigned long combine(byte w,byte h,byte l){
    return 65536UL*w+256UL*h+l;
}
void format(unsigned long n){
    byte i;
    if(n>999999UL){
        for(i=0;i<6;i++)screen[i]=11;
        return;
    }
    for(i=6;i>0;i--){
        if(i<6 && n==0)screen[i-1]=10;
        else screen[i-1]=n%10;
        n=n/10;
    }
}
void main(void){
    byte j=0;
    unsigned long result;
    P1=255;P3|=0x20;
    TMOD=0x52;ET0=1;ET1=1;EA=1;
    start();
    for(;;){
        if(ready){
            result=combine(wraps,hi,lo);
            start();
            format(result);
        }
        P1=255;
        XBYTE[0x7FFF]=glyph[screen[j]];
        P1=digit[j];
        if(++j==6)j=0;
    }
}
