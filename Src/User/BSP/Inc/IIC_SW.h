#include "fm33fk5xx_fl.h"

/******************************************************************************************/
/* 引脚 定义 */

#define IIC_SCL_GPIO_PORT               GPIOB
#define IIC_SCL_GPIO_PIN                FL_GPIO_PIN_8

#define IIC_SDA_GPIO_PORT               GPIOB
#define IIC_SDA_GPIO_PIN                FL_GPIO_PIN_9

/******************************************************************************************/

/* IO操作 */
#define IIC_SCL(x)        do{ x ? \
						SET_BIT(IIC_SCL_GPIO_PORT->DSET, ((IIC_SCL_GPIO_PIN & 0xffff) << 0x0U)):\
                        SET_BIT(IIC_SCL_GPIO_PORT->DRST, ((IIC_SCL_GPIO_PIN & 0xffff) << 0x0U));\
                   }while(0)     /* SCL */
	

#define IIC_SDA(x)        do{ x ? \
						SET_BIT(IIC_SDA_GPIO_PORT->DSET, ((IIC_SDA_GPIO_PIN & 0xffff) << 0x0U)):\
                        SET_BIT(IIC_SDA_GPIO_PORT->DRST, ((IIC_SDA_GPIO_PIN & 0xffff) << 0x0U));\
                   }while(0)     /* SDA */
			
#define IIC_READ_SDA   (((FL_GPIO_ReadInputPort(IIC_SDA_GPIO_PORT) & IIC_SDA_GPIO_PIN) != 0U) ? 1U : 0U)/* 读取SDA */

/* IIC所有操作函数 */
void iic_init(void);            /* 初始化IIC的IO口 */
void iic_start(void);           /* 发送IIC开始信号 */
void iic_stop(void);            /* 发送IIC停止信号 */
void iic_ack(void);             /* IIC发送ACK信号 */
void iic_nack(void);            /* IIC不发送ACK信号 */
uint8_t iic_wait_ack(void);     /* IIC等待ACK信号 */
void iic_send_byte(uint8_t txd);/* IIC发送一个字节 */
uint8_t iic_read_byte(unsigned char ack);/* IIC读取一个字节 */


