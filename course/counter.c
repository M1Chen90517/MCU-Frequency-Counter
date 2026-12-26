#include <reg51.h>
#include <absacc.h>
#define uchar unsigned char
#define ulong unsigned long
#define uint  unsigned int
bit flag=0;
uchar FreqH=0,FreqL=0;
uchar times=0x14,count=0;
ulong FreqData,Freq;
uchar code LED[11]=
{0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0xFF};
uchar code dispbit[6]={0xDF,0xEF,0xF7,0xFB,0xFD,0xFE};

void Time0_int(void)interrupt 1 using 1
{
     TH0=0x3C;
	 TL0=0xB0;
	 times--;
	 if(times==0)
	 {
	    times=0x14;
		TR1=0;
		TR0=0;
		FreqH=TH1;
		FreqL=TL1;
		TH1=0x00;
		TL1=0x00;
		flag=1;
	 }
}

void Time1_int(void)interrupt 3 using 1
{
     count++;
}

void main()
{
     uchar i,j=0,disp[6];
	 TMOD=0x51;
	 TH0=0x3C;
	 TL0=0xB0;
	 TH1=0x00;
	 TL1=0x00;

	 EA=1;
	 ET0=1;
	 ET1=1;
	 TR0=1;
	 TR1=1;
	 while(1)
	 {
	      P1=dispbit[j];
		  XBYTE[0x7FFF]=LED[disp[j]];
		  j++;
		  if(j==6)
		     j=0;
		  if(flag==1)
		  {
		     FreqData=count*65536+(ulong)FreqH*256+(ulong)FreqL;
			 count=0;
			 flag=0;
			 TR0=1;
			 TR1=1;
		  }
		  for(i=0;i<6;i++)
		  {
		      disp[i]=0;
		  }
		  Freq=FreqData;
		  i=5;
		  while(Freq/10)
		  {
		        disp[i]=Freq%10;
			    Freq=Freq/10;
			    i--;
		  }
		  disp[i]=Freq;
		  for(i=0;i<5;i++)
		  {
		      if(disp[i]==0)
			     disp[i]=0x0A;
			  else break;
		  }
	 }
}
