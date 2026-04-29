#include "Touch.h"
#include "Touch_ft6336.h"
#include "LCD.h"
#include "HAL_I2C.h"

#include "string.h"


void FT6336_GPIO_Init()
{
	FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

	GPIO_InitStruct.pin = FT_RST_Pin;
	GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
	GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
	GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
	GPIO_InitStruct.analogSwitch = FL_DISABLE;
	GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
	(void)FL_GPIO_Init(FT_RST_Port, &GPIO_InitStruct);
}
///*****************************************************************************
// * @name       :uint8_t FT5426_WR_Reg(uint16_t reg,uint8_t *buf,uint8_t len)
// * @date       :2020-05-13
// * @function   :Write data to ft5426 once
// * @parameters :reg:Start register address for written
//								buf:the buffer of data written
//								len:Length of data written
// * @retvalue   :0-Write succeeded
//								1-Write failed
//******************************************************************************/
uint8_t FT6336_WR_Reg(uint16_t reg, uint8_t *buf, uint8_t len)
{
	// return I2C_Write_Bottom(I2C0, FT_CMD_WR, reg, 1, buf, len);
	return HAL_I2C_Transmit(I2C1, FT_CMD_WR, reg, buf, 1);
}

///*****************************************************************************
// * @name       :void FT5426_RD_Reg(uint16_t reg,uint8_t *buf,uint8_t len)
// * @date       :2020-05-13
// * @function   :Read data to ft5426 once
// * @parameters :reg:Start register address for read
//								buf:the buffer of data read
//								len:Length of data read
// * @retvalue   :none
//******************************************************************************/
void FT6336_RD_Reg(uint16_t reg, uint8_t *buf, uint8_t len)
{
	// I2C_Read_Bottom(I2C0, FT_CMD_WR, reg, 1, buf, len);
	HAL_I2C_Receive(I2C1, FT_CMD_WR, reg, buf, len);
}

///*****************************************************************************
// * @name       :uint8_t FT5426_Init(void)
// * @date       :2020-05-13
// * @function   :Initialize the ft5426 touch screen
// * @parameters :none
// * @retvalue   :0-Initialization successful
//								1-initialization failed
//******************************************************************************/
uint8_t FT6336_Init(void)
{
	FT6336_GPIO_Init();
	uint8_t temp[2];
	FT_RST_CLEAR;
	FL_DelayMs(10);
	FT_RST_SET;
	FL_DelayMs(500);
	// vTaskDelay(500);
	//	temp[0]=0;
	//	FT6336_WR_Reg(FT_DEVIDE_MODE,temp,1);	//进入正常操作模式
	//	FT6336_WR_Reg(FT_ID_G_MODE,temp,1);		//查询模式
	temp[0]=40;								//触摸有效值，22，越小越灵敏
	FT6336_WR_Reg(FT_ID_G_THGROUP,temp,1);	//设置触摸有效值
	FT6336_RD_Reg(FT_ID_G_FOCALTECH_ID, &temp[0], 1);
	if (temp[0] != 0x11)
	{
		return 1;
	}
	FT6336_RD_Reg(FT_ID_G_CIPHER_MID, &temp[0], 2);
	if (temp[0] != 0x26)
	{
		return 1;
	}
	if ((temp[1] != 0x00) && (temp[1] != 0x01) && (temp[1] != 0x02))
	{
		return 1;
	}
	FT6336_RD_Reg(FT_ID_G_CIPHER_HIGH, &temp[0], 1);
	if (temp[0] != 0x64)
	{
		return 1;
	}
	//	temp[0]=12;								//激活周期，不能小于12，最大14
	//	FT6336_WR_Reg(FT_ID_G_PERIODACTIVE,temp,1);
	// 读取版本号，参考值：0x3003
	//	FT6336_RD_Reg(FT_ID_G_LIB_VERSION,&temp[0],2);
	//	if(temp[0]==0X10&&temp[1]==0X01)//版本:0X3003
	//	{
	//		printf("CTP ID:%x\r\n",((u16)temp[0]<<8)+temp[1]);
	//		return 0;
	//	}
	return 0;
}

const uint16_t FT6336_TPX_TBL[2] = {FT_TP1_REG, FT_TP2_REG};

///*****************************************************************************
// * @name       :uint8_t FT5426_Scan(void)
// * @date       :2020-05-13
// * @function   :Scan touch screen (query mode)
// * @parameters :none
// * @retvalue   :Current touch screen status
//								0-No touch
//								1-With touch
//******************************************************************************/
u8 FT6336_Scan(void)
{
	u8 buf[4];
	u8 i = 0;
	u8 res = 0;
	u8 temp;
	u8 mode;
	static u8 t = 0; // 控制查询间隔,从而降低CPU占用率
	t++;
	if ((t % 20) == 0 || t < 100) // 空闲时,每进入10次CTP_Scan函数才检测1次,从而节省CPU使用率
	{
		FT6336_RD_Reg(FT_REG_NUM_FINGER, &mode, 1); // 读取触摸点的状态
		if (mode && (mode < 3))
		{
			temp = 0XFF << mode; // 将点的个数转换为1的位数,匹配tp_dev.sta定义
			tp_dev.sta = (~temp) | TP_PRES_DOWN | TP_CATH_PRES;
			for (i = 0; i < CTP_MAX_TOUCH; i++)
			{
				FT6336_RD_Reg(FT6336_TPX_TBL[i], buf, 4); // 读取XY坐标值
				if (tp_dev.sta & (1 << i))				  // 触摸有效?
				{
					switch (lcddev.dir)
					{
					case 0:
						tp_dev.x[i] = ((u16)(buf[0] & 0X0F) << 8) + buf[1];
						tp_dev.y[i] = ((u16)(buf[2] & 0X0F) << 8) + buf[3];
						break;
					case 1:
						tp_dev.y[i] = lcddev.height - (((u16)(buf[0] & 0X0F) << 8) + buf[1]);
						tp_dev.x[i] = ((u16)(buf[2] & 0X0F) << 8) + buf[3];
						break;
					case 2:
						tp_dev.x[i] = lcddev.width - (((u16)(buf[0] & 0X0F) << 8) + buf[1]);
						tp_dev.y[i] = lcddev.height - (((u16)(buf[2] & 0X0F) << 8) + buf[3]);
						break;
					case 3:
						tp_dev.y[i] = ((u16)(buf[0] & 0X0F) << 8) + buf[1];
						tp_dev.x[i] = lcddev.width - (((u16)(buf[2] & 0X0F) << 8) + buf[3]);
						break;
					}
					// if((buf[0]&0XF0)!=0X80)tp_dev.x[i]=tp_dev.y[i]=0;//必须是contact事件，才认为有效
					// printf("x[%d]:%d,y[%d]:%d\r\n",i,tp_dev.x[i],i,tp_dev.y[i]);
				}
			}
			res = 1;
			if (tp_dev.x[0] == 0 && tp_dev.y[0] == 0)
				mode = 0; // 读到的数据都是0,则忽略此次数据
			t = 0;		  // 触发一次,则会最少连续监测10次,从而提高命中率
		}
	}
	if (mode == 0) // 无触摸点按下
	{
		if (tp_dev.sta & TP_PRES_DOWN) // 之前是被按下的
		{
			tp_dev.sta &= ~(1 << 7); // 标记按键松开
		}
		else // 之前就没有被按下
		{
			tp_dev.x[0] = 0xffff;
			tp_dev.y[0] = 0xffff;
			tp_dev.sta &= 0XE0; // 清除点有效标记
		}
	}
	if (t > 240)
		t = 20; // 重新从10开始计数
	return res;
}
