#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Key.h"
#include "LightSensor.h"
#include "Time_Setting.h"


void Data_update(void);

uint8_t SettingMode=0; 
uint8_t KeyNum;      //遞增或遞減及確認鍵變數

volatile uint16_t sec=45;
uint16_t min=59;
uint16_t hr=11;

uint16_t day=31;
uint16_t mon=12;
uint16_t year=2026;
uint16_t am_pm=1;


int main()
{
	OLED_Init();
	Timer_Init();
	Key_Init();
	LightSensor_Init();
	
	while(1)
	{
		if(sec>=60)
		{
			min++;
			sec=0;
		}
		if(min==60)
		{
			hr++;
			min=0;
			if(hr%12==0)
			{
				am_pm=1-am_pm;
				if(am_pm==0)
				{
					day++;
					Data_update();
				}
			}
			if(hr==13)
			{
				hr=1;
			}
		}
		if(LightSensor_Get()==1) //若B13輸出高平(光線較暗)
		{
			OLED_Clear(); //OLED清屏
		}else
		{
			OLED_ShowString(1,6,":");
			OLED_ShowString(1,3,":");
			OLED_ShowString(4,5,"/");
			OLED_ShowString(4,8,"/");
			if(am_pm%2==0)           //顯示AM,PM
			{
				OLED_ShowString(1,15,"AM");
			}else if(am_pm%2==1)
			{
				OLED_ShowString(1,15,"PM");
			}
			OLED_ShowNum(1,7,sec,2); //顯示秒
			OLED_ShowNum(1,4,min,2); //顯示分
			OLED_ShowNum(1,1,hr,2);  //顯示時
			OLED_ShowNum(4,1,year,4);//顯示年份
			OLED_ShowNum(4,6,mon,2); //顯示月份
			OLED_ShowNum(4,9,day,2); //顯示日期
		}
		
		KeyNum=Key_GetNum(); //按鍵掃描
		
		/*呼叫調時狀態機*/
		TimeSetting(&SettingMode,KeyNum,&hr,&min,&sec,&am_pm,&day,&mon,&year);
	}
}


void Data_update(void){
	//  日(大月)
	if(mon==1||mon==3||mon==5||mon==7||mon==8||mon==10||mon==12)
	{
		if(day==32)
		{
			day=1;
			mon++;
		}

	//  日(小月)
	}else if(mon==4||mon==6||mon==9||mon==11)
	{
		if(day==31)
		{
			day=1;
			mon++;
		}
			
	//  日(閏年2月)
	}else if(mon==2&&((year%4==0&&year%100!=0)||(year%100==0&&year%400==0)))
	{
		if(day==30)
		{
			day=1;
			mon++;
		}
		
	//  日(平年2月)
	}else if(mon==2&&!((year%4==0&&year%100!=0)||(year%400==0)))
	{
		if(day==29)
		{
			day=1;
			mon++;
		}
	}
	//  月
	if(mon==13)
	{
		mon=1;
		year++;
	}
}
