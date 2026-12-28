#include "stm32f10x.h"
#include "OLED_Font.h"

/*Pin腳配置*/
#define OLED_W_SCL(x)		GPIO_WriteBit(GPIOB, GPIO_Pin_8, (BitAction)(x))
#define OLED_W_SDA(x)		GPIO_WriteBit(GPIOB, GPIO_Pin_9, (BitAction)(x))

/*Pin腳初始化*/
void OLED_I2C_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; //將SDA,SCL皆設為開漏輸出
	//開漏輸出:輸出0,訊號拉到GND,輸出1,釋放訊號線
	//開漏輸出的 1 是MCU釋放這條訊號線，讓上拉電阻將訊號拉高
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	OLED_W_SCL(1); //透過上拉電阻釋放時鐘線
	OLED_W_SDA(1); //透過上拉電阻釋放訊號線
}

/**
  * @brief  I2C_起始條件
  * @param  無參數
  * @retval 無回傳值
  */
void OLED_I2C_Start(void)
{
	OLED_W_SDA(1); //SDA可能是0也可能是1,I2C之基本時序不論哪一種,結束時SCL皆為0
	               //而我們在SCL為低位時可變化SDA數據,所以先將SDA拉至高位
	OLED_W_SCL(1); //接著將SCL拉高位(也可能SCL原本剛好就是高位)
	//也就是說當I2C_Start被呼叫當作一般起始條件,那SCL,SDA本來就是高位
	//但若I2C_Start被呼叫時是接在複合格式之PA後,以上兩條可確保SCL,SDA皆為高位
	OLED_W_SDA(0); //如Start基本時序圖SCL高位時,SDA拉低
	OLED_W_SCL(0); //接著如Start基本時序圖SCL拉低
}

/**
  * @brief  I2C_停止條件
  * @param  無參數
  * @retval 無回傳值
  */
void OLED_I2C_Stop(void)
{
	OLED_W_SDA(0); //I2C_Stop在發送及接收應答後,SDA可能為高or低位,所以先拉低
	//Stop condition本身並不要求SCL要從低位開始,不過此處確實6大基本時序
	//除了Stop condition外都是以SCL低位結束,因此確實能不寫I2C_SCL=0;
	OLED_W_SCL(1); //將SCL拉高再將SDA拉高才是形成Stop condition之條件
	OLED_W_SDA(1);
}
// 這樣寫就是確實讓SDA在SCL為高位時, 從低位拉高

/**
  * @brief  I2C_傳送1Byte(Byte Write)
  * @param  欲傳送之1個Byte
  * @retval 無回傳值
  */
void OLED_I2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i++) //循環8次寫8位
	{
		OLED_W_SDA(!!(Byte & (0x80 >> i)));
		//Byte&0x80本身只輸出0x80or0x00,但SDA在此只可表示高低位(0or1)
		//將0x80or0x00指定給SDA時用!!隱性轉型,且會遵守C語言裡非0即為真之規則
		//即0x80表1,0x40表1,0x70表1;只有0x00表示0
		
		//也可寫成OLED_W_SDA((Byte&(0x80>>i))?1:0);
		//條件式 ? 條件成立時的結果 : 條件不成立時的結果;
		//(Byte&(0x80>>i))非0則SDA=1;(Byte&(0x80>>i))為0則SDA=0
		
		OLED_W_SCL(1);//SCL拉高,讓從機讀數據
		OLED_W_SCL(0);//SCL拉低,準備在讓MCU寫數據
	}
//	OLED_W_SDA(1); /*這常還要有這行,主機STM32釋放SDA，讓從機(OLED)回應*/
	OLED_W_SCL(1);	// 第9個 Clock
	// 第9個Clock其實是用來讀取從機(OLED)發出之ACK
	// ACK = 讀取SDA的結果
	OLED_W_SCL(0);
}

/**
  * @brief  OLED寫命令
  * @param  Command 要寫入之指令
  * @retval 無回傳值
  */
void OLED_WriteCommand(uint8_t Command)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//從機地址
	OLED_I2C_SendByte(0x00);		//寫指令
	OLED_I2C_SendByte(Command); 
	OLED_I2C_Stop();
}

/**
  * @brief  OLED寫數據
  * @param  欲寫入之數據
  * @retval 無回傳值
  */
void OLED_WriteData(uint8_t Data)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//從機地址
	OLED_I2C_SendByte(0x40);		//寫指令
	OLED_I2C_SendByte(Data);
	OLED_I2C_Stop();
}

/**
  * @brief  OLED設定游標位置
  * @param  Y 以左上角為原點，向下方之坐標，範圍：0~7
  * @param  X 以左上角為原點，向右方之坐標，範圍：0~127
  * @retval 無回傳值
  */
void OLED_SetCursor(uint8_t Y, uint8_t X)
{
	OLED_WriteCommand(0xB0 | Y);					//設定Y位置
	OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));	//設定X位置高4位
	OLED_WriteCommand(0x00 | (X & 0x0F));			//設定X位置低4位
}

/**
  * @brief  OLED清屏
  * @param  無參數
  * @retval 無回傳值
  */
void OLED_Clear(void)
{  
	uint8_t i, j;
	for (j = 0; j < 8; j++)
	{
		OLED_SetCursor(j, 0);
		for(i = 0; i < 128; i++)
		{
			OLED_WriteData(0x00);
		}
	}
}

/**
  * @brief  OLED顯示一個字元
  * @param  Line 行位置，範圍：1~4
  * @param  Column 列位置，範圍：1~16
  * @param  Char 欲顯示之1個字元的一个字符，範圍：ASCII可見字元
  * @retval 無回傳值
  */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{      	
	uint8_t i;
	OLED_SetCursor((Line - 1) * 2, (Column - 1) * 8);		//設定游標位置在上半部分
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i]);			//顯示上半部分内容
	}
	OLED_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);	//設定游標位置在下半部分
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);		//顯示下半部分内容
	}
}

/**
  * @brief  OLED顯示字串
  * @param  Line 起始行位置，範圍：1~4
  * @param  Column 起始列位置，範圍：1~16
  * @param  String 欲顯示之字串，範圍：ASCII可見字元
  * @retval 無回傳值
  */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i++)
	{
		OLED_ShowChar(Line, Column + i, String[i]);
	}
}

/**
  * @brief  OLED次方函式
  * @retval 無回傳值為X的Y次方
  */
uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}

/**
  * @brief  OLED顯示數字（十進制，無號數）
  * @param  Line 起始行位置，範圍：1~4
  * @param  Column 起始列位置，範圍：1~16
  * @param  Number 欲顯示之數字，範圍：0~4294967295
  * @param  Length 欲顯示之數字其長度，範圍：1~10
  * @retval 無回傳值
  */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}

/**
  * @brief  OLED顯示數字（十進制，有號數）
  * @param  Line 起始行位置，範圍：1~4
  * @param  Column 起始列位置，範圍：1~16
  * @param  Number 欲顯示之數字，範圍：-2147483648~2147483647
  * @param  Length 欲顯示之數字其長度，範圍：1~10
  * @retval 無回傳值
  */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length)
{
	uint8_t i;
	uint32_t Number1;
	if (Number >= 0)
	{
		OLED_ShowChar(Line, Column, '+');
		Number1 = Number;
	}
	else
	{
		OLED_ShowChar(Line, Column, '-');
		Number1 = -Number;
	}
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i + 1, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}


/**
  * @brief  OLED初始化
  * @param  無參數
  * @retval 無回傳值
  */
void OLED_Init(void)
{
	uint32_t i, j;
	
	for (i = 0; i < 1000; i++)			
	{
		for (j = 0; j < 1000; j++);
	}
	
	OLED_I2C_Init();			
	
	OLED_WriteCommand(0xAE);	
	
	OLED_WriteCommand(0xD5);	
	OLED_WriteCommand(0x80);
	
	OLED_WriteCommand(0xA8);	
	OLED_WriteCommand(0x3F);
	
	OLED_WriteCommand(0xD3);	
	OLED_WriteCommand(0x00);
	
	OLED_WriteCommand(0x40);	
	
	OLED_WriteCommand(0xA1);	
	
	OLED_WriteCommand(0xC8);	

	OLED_WriteCommand(0xDA);	
	OLED_WriteCommand(0x12);
	
	OLED_WriteCommand(0x81);	
	OLED_WriteCommand(0xCF);

	OLED_WriteCommand(0xD9);	
	OLED_WriteCommand(0xF1);

	OLED_WriteCommand(0xDB);	
	OLED_WriteCommand(0x30);

	OLED_WriteCommand(0xA4);	

	OLED_WriteCommand(0xA6);	

	OLED_WriteCommand(0x8D);	
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0xAF);	
		
	OLED_Clear();				
}
