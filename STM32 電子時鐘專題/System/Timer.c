#include "stm32f10x.h"                  // Device header

extern volatile uint16_t sec;
//跨文件使用變數,可在欲使用變數之文件上方用extern宣告
//相當於告訴IDE有Num這個變數在其他文件中宣告了,你自己去找(IDE會自行找到main.c)
//然後對extern宣告之變數之存取或賦值是對main.c中之變數操作
//其實標頭檔中之函式宣告也是利用extern

void Timer_Init(void)
{
	//step1:開啟時鐘
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

	//step2:選擇時基單元之時鐘
	TIM_InternalClockConfig(TIM2);
	//將時基單元之時鐘選為內部時鐘,參數TIM2,這樣TIM2之時基單元就由內部時鐘驅動了

	//step3:配置時基單元
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	//選取TIM_ClockDivision右鍵跳轉定義,指定時鐘分頻,該參數可為
	//TIM_Clock_Division_CKD中的值,在STM32PPT第91頁輸入濾波,其實就是該濾波器之
	//採樣頻率,不過在此隨便配置即可,選取TIM_Clock_Division_CKD按Ctrl+F Find next
	//TIM_CKD_DIV1為1分頻(不分頻),TIM_CKD_DIV2為2分頻,TIM_CKD_DIV4為4分頻
	//在此選1分頻即可
	
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	//選取TIM_CounterMode 計數器模式,右鍵跳轉定義,由定義可知該參數可為
	//TIM_Counter_Mode中的值,選取TIM_Counter_Mode按Ctrl+F Find next
	//TIM_CounterMode_Up為向上計數,TIM_CounterMode_Down為向下計數,
	//TIM_CounterMode_CenterAligned1,2,2為3種中央對齊之模式
	//在此選向上計數即可
	
	TIM_TimeBaseInitStructure.TIM_Period = 10000-1;
	//Period,週期 就是ARR自動重裝器之值
	//CK_CNT_OV=CK_CNT/(ARR+1)=CK_PSC/(PSC+1)/(ARR+1)
	//也就是定時頻率=72M/(PSC+1)/(ARR+1)
	//若要定時1(s)也就是定時頻率為1Hz,所以可以ARR給10000-1,PSC給7200-1
	//因自動重裝計數器和預分頻器皆有1個數之偏差,因此要減1
	
	TIM_TimeBaseInitStructure.TIM_Prescaler = 7200-1;
	//Prescaler,就是PSC預分頻器之值
	//CK_CNT_OV=CK_CNT/(ARR+1)=CK_PSC/(PSC+1)/(ARR+1)
	//也就是定時頻率=72M/(PSC+1)/(ARR+1)
	//若要定時1(s)也就是定時頻率為1Hz,所以可以ARR給10000-1,PSC給7200-1
	//因自動重裝計數器和預分頻器皆有1個數之偏差,因此要減1
	
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	//RepetitionCounter,重複計數器之值,高級定時器才有,此處用不到
	//,因此在此給0即可
	
	//以上3個參數為時基單元中重要暫存器之參數,但並不包括CNT計數器之參數
	//,CNT計數器之參數可用SetCounter和GetCounter兩個函式來操作
	
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure); //調用初始化時基單元之函式
	//第一個參數為指定之定時器,第二個參數為結構體之指標
	//注意:預分頻器中有1個緩衝暫存器,所以我們對預分頻器寫得值只有在更新事件才生效
	//,而該函式在Timer初始化時,為了讓我們對預分頻器寫得值立刻起作用
	//,因此該函式之定義最後一句其實寫了立刻手動生成更新事件,讓預分頻器值立刻生效
	//,副作用就是初始化後,更新事件和更新中斷同時發生,而更新中斷會置更新中斷標誌
	//位為1,因此立刻進入中斷函式,而解法就是在TIM_TimeBaseInit後,手動清除更新中斷
	//標誌位
	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
	//手動清除被TIM_TimeBaseInit置1的更新中斷標誌位,避免初始化完就進中斷之問題
	
	//step4:使能中斷
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE); //調用使能中斷之函式
	//又見跳轉函式定義,第一個參數為指定之定時器,
	//第二個參數可選TIM_IT_Update就是更新中斷
	//第三個參數NewState,可選ENABLE or DISABLE,在此選ENABLE
	//以上這樣就開啟了更新中斷到NVIC之硬體線路
	
	//step5:配置NVIC
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	//配置NVIC優先級分組,選擇分組2
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel=TIM2_IRQn; 
	//TIM2_IRQn,定時器2在NVIC之通道
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	//可填ENABLE or DISABLE,在此選ENABLE
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;
	//搶占優先級
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;
	//響應優先級
	NVIC_Init(&NVIC_InitStructure);

	//step6:啟動定時器
	TIM_Cmd(TIM2,ENABLE);
	//至此完成定時中斷之初始化
}


void TIM2_IRQHandler(void) 
	//在Start的startup中找到TIM2_IRQHandler,為定時器2之中斷函式
	//當定時器2產生更新中斷時,該函式會自動執行
{
	//進入中斷函式後,保險起見還是檢查中斷標誌位
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET) 
	//查看TIM2之更新中斷標誌位,若更新中斷標誌位==SET就執行以下
	{
		sec++;
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
		//清除TIM2之更新中斷標誌位
	}
}
