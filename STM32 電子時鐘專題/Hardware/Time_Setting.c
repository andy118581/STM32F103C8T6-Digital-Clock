#include "stm32f10x.h"                  // Device header
#include "OLED.h"

uint16_t GetMaxDay(uint16_t mon,uint16_t year)
{
	if(mon==2)
	{
		if((year%4==0&&year%100!=0)||(year%400==0))
		{
			return 29;
		}else
		{
			return 28;
		}
	}else if(mon==4||mon==6||mon==9||mon==11)
	{
		return 30;
	}else
	{
		return 31;
	}
}



		/*調時狀態機*/
void TimeSetting(uint8_t *SettingMode,uint8_t KeyNum,uint16_t *hr,uint16_t *min,volatile uint16_t *sec,uint16_t *am_pm,uint16_t *day,uint16_t *mon,uint16_t *year)
{
	switch((*SettingMode))
	{
		case 0:
			if(KeyNum==1)
			{
				TIM_Cmd(TIM2,DISABLE);;
				*SettingMode=1;
			}
			break;
		case 1:
			if(KeyNum==1)
			{
				(*hr)++;
				if(*hr>12)
				{
					*hr=1;
				}
				OLED_ShowNum(1,1,*hr,2);;
			}else if(KeyNum==2)
			{
				if(*hr<=1)
				{
					*hr=12;
				}else
				{
					(*hr)--;
				}
				OLED_ShowNum(1,1,*hr,2);
			}else if(KeyNum==3)
			{
				*SettingMode=2;
			}
			break;
		case 2:
			if(KeyNum==1)
			{
				(*min)++;
				if(*min>59)
				{
					*min=0;
				}
				OLED_ShowNum(1,4,*min,2);
			}else if(KeyNum==2)
			{
				if(*min==0)
				{
					*min=59;
				}else
				{
					(*min)--;
				}
				OLED_ShowNum(1,4,*min,2);
			}else if(KeyNum==3)
			{
				*SettingMode=3;
			}
			break;
		case 3:
			if(KeyNum==1)
			{
				(*sec)++;
				if(*sec>59)
				{
					*sec=0;
				}
				OLED_ShowNum(1,7,*sec,2);
			}else if(KeyNum==2)
			{
				if(*sec==0)
				{
					*sec=59;
				}else
				{
					(*sec)--;
				}
				OLED_ShowNum(1,7,*sec,2);
			}else if(KeyNum==3)
			{
				*SettingMode=4;
			}
			break;
		case 4:
			if(KeyNum==1)
			{
				*am_pm=1-*am_pm;
			}else if(KeyNum==2)
			{
				*am_pm=1-*am_pm;
			}else if(KeyNum==3)
			{
				*SettingMode=5;
			}
			if(*am_pm==0)
			{
				OLED_ShowString(1,15,"AM");
			}else
			{
				OLED_ShowString(1,15,"PM");
			}
			break;
		case 5:
			if(KeyNum==1)
			{
				(*year)++;
				if(*year>9999)
				{
					*year=1;
				}
				OLED_ShowNum(4,1,*year,4);
			}else if(KeyNum==2)
			{
				if(*year<=1)
				{
					*year=9999;
				}else
				{
					(*year)--;
				}
				OLED_ShowNum(4,1,*year,4);
			}else if(KeyNum==3)
			{
				*SettingMode=6;
			}
			break;
		case 6:
			if(KeyNum==1)
			{
				(*mon)++;
				if((*mon)>12)
				{
					(*mon)=1;
				}
				OLED_ShowNum(4,6,*mon,2);
			}else if(KeyNum==2)
			{
				if((*mon)==1)
				{
					(*mon)=12;
				}else
				{
					(*mon)--;
				}
				OLED_ShowNum(4,6,*mon,2);
			}else if(KeyNum==3)
			{
				*SettingMode=7;
			}
			break;
		case 7:
			if(KeyNum==1)
			{
				(*day)++;
				if(*day>GetMaxDay(*mon,*year))
				{
					*day=1;
				}
				OLED_ShowNum(4,9,*day,2);
			}else if(KeyNum==2)
			{
				if(*day<=1)
				{
					*day=GetMaxDay(*mon,*year);
				}else
				{
					(*day)--;
				}
				OLED_ShowNum(4,9,*day,2);
			}else if(KeyNum==3)
			{
				*SettingMode=8;
			}
			break;
		case 8:
			TIM_Cmd(TIM2,ENABLE);
			*SettingMode=0;
		break;
	}	
}
