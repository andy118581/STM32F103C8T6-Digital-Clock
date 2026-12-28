#include "stm32f10x.h"                  // Device header


void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	//APB2外設時鐘控制函式
	
	//配置端口模式,先定義結構體
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	//調用GPIO初始化函式
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	//將GPIO pin 1,2設為高平,這樣GPIO初始化後讓LED默認為關閉,不會自動亮起
	GPIO_SetBits(GPIOA,GPIO_Pin_1 | GPIO_Pin_2);
}


void LED1_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
}


void LED1_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_1);
}


void LED1_Turn(void) //調用該函式後,PA1之狀態取反
{
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_1) == 0) 
	//如果讀取GPIOA第1位之輸出數據暫存器為0(低平,LED亮)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_1);
		//就執行GPIO_SetBits將GPIOA第1位設為高平(LED熄滅)
	}else
	//反之則
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_1);
		//執行GPIO_ResetBits將GPIOA第1位設為低平(LED亮起)
	}
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_2);
}


void LED2_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_2);
}


void LED2_Turn(void) //調用該函式後,PA2之狀態取反
{
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_2) == 0) 
	//如果讀取GPIOA第2位之輸出數據暫存器為0(低平,LED亮)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_2);
		//就執行GPIO_SetBits將GPIOA第2位設為高平(LED熄滅)
	}else
	//反之則
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_2);
		//執行GPIO_ResetBits將GPIOA第2位設為低平(LED亮起)
	}
}
