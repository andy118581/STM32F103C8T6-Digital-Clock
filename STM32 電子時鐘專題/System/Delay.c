#include "stm32f10x.h"

/**
  * @brief  微秒延時
  * @param  xus 延時己微秒，範圍：0~233015
  * @retval 無回傳值
  */
void Delay_us(uint32_t xus)
{
	SysTick->LOAD = 72 * xus;				
	SysTick->VAL = 0x00;					
	SysTick->CTRL = 0x00000005;				
	while(!(SysTick->CTRL & 0x00010000));	
	SysTick->CTRL = 0x00000004;				
}

/**
  * @brief  毫秒延時
  * @param  xms 延時幾毫秒，範圍：0~4294967295
  * @retval 無回傳值
  */
void Delay_ms(uint32_t xms)
{
	while(xms--)
	{
		Delay_us(1000);
	}
}
 
/**
  * @brief  秒延時
  * @param  xs 延時幾秒，範圍：0~4294967295
  * @retval 無回傳值
  */
void Delay_s(uint32_t xs)
{
	while(xs--)
	{
		Delay_ms(1000);
	}
} 
