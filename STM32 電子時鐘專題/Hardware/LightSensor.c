#include "stm32f10x.h"                  // Device header

void LightSensor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	//APB2外設時鐘控制函式,光敏傳感器I/O插在B13,因此參數為GPIOB
	
	//配置端口模式,先定義結構體
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //此處GPIO須為上拉輸入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//此處配置之speed為GPIO輸出速度,而輸入速度下該參數其實沒用(隨便填)
	
	//調用GPIO初始化函式初始化GPIOB
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}


uint8_t LightSensor_Get(void)
{
	return GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_13); //光線暗PB13會輸出高平(1)
}
