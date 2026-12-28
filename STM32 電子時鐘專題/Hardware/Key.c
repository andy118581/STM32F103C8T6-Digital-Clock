#include "stm32f10x.h"                  // Device header
#include "Delay.h"


void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	//APB2外設時鐘控制函式,按鍵插在B1及B11,因此參數為GPIOB
	
	//配置端口模式,先定義結構體
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //此處GPIO須為上拉輸入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//此處配置之speed為GPIO輸出速度,而輸入速度下該參數其實沒用(隨便填)
	
	//調用GPIO初始化函式初始化GPIOB
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}


uint8_t Key_GetNum(void)
{
	uint8_t keynum = 0; //宣告KeyNum = 0,即沒有按鍵按下,KeyNum就回傳0
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0)
	//回傳值即為GPIOB之GPIO_Pin_0的值,0表低平,1表高平
	//若GPIO_ReadInputDataBit之回傳值為0,表示按鍵按下
	{
		Delay_ms(20); //按下按鍵Delay20毫秒消斗
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0) 
		//按鍵按住不放即卡在while
		Delay_ms(20); //鬆開按鍵Delay20毫秒消斗
		keynum = 1;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
	//回傳值即為GPIOB之GPIO_Pin_1的值,0表低平,1表高平
	//若GPIO_ReadInputDataBit之回傳值為0,表示按鍵按下
	{
		Delay_ms(20); //按下按鍵Delay20毫秒消斗
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0) 
		//按鍵按住不放即卡在while
		Delay_ms(20); //鬆開按鍵Delay20毫秒消斗
		keynum = 2;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==0)
	//回傳值即為GPIOB之GPIO_Pin_10的值,0表低平,1表高平
	//若GPIO_ReadInputDataBit之回傳值為0,表示按鍵按下
	{
		Delay_ms(20); //按下按鍵Delay20毫秒消斗
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==0) 
		//按鍵按住不放即卡在while
		Delay_ms(20); //鬆開按鍵Delay20毫秒消斗
		keynum = 3;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0)
	//回傳值即為GPIOB之GPIO_Pin_11的值,0表低平,1表高平
	//若GPIO_ReadInputDataBit之回傳值為0,表示按鍵按下
	{
		Delay_ms(20); //按下按鍵Delay20毫秒消斗
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0) 
		//按鍵按住不放即卡在while
		Delay_ms(20); //鬆開按鍵Delay20毫秒消斗
		keynum = 4;
	}
	return keynum;
}
