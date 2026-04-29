#ifndef __ES8388_H
#define __ES8388_H
#include "fm33fk5xx_fl.h"

#define ES8388_ADDR 0x10 /* ES8388的器件地址,固定为0x10 */

uint8_t ES8388_init(void);                                           /* ES8388初始化 */
uint8_t ES8388_write_reg(uint8_t reg, uint8_t val);                  /* ES8388写寄存器 */
uint8_t ES8388_read_reg(uint8_t reg);                                /* ES8388读寄存器 */
void ES8388_i2s_cfg(uint8_t fmt, uint8_t len);                       /* 设置I2S工作模式 */
void ES8388_hpvol_set(uint8_t volume);                               /* 设置耳机音量 */
void ES8388_spkvol_set(uint8_t index, uint8_t volume);               /* 设置喇叭音量 */
void ES8388_3d_set(uint8_t depth);                                   /* 设置3D环绕声 */
void ES8388_adda_cfg(uint8_t dacen, uint8_t adcen);                  /* ES8388 DAC/ADC配置 */
void ES8388_output_cfg(uint8_t o1en, uint8_t o2en);                  /* ES8388 DAC输出通道配置 */
void ES8388_mic_gain(uint8_t gain);                                  /* ES8388 MIC增益设置(MIC PGA增益) */
void ES8388_alc_ctrl(uint8_t sel, uint8_t maxgain, uint8_t mingain); /* ES8388 ALC设置 */
void ES8388_input_cfg(uint8_t in);                                   /* ES8388 ADC输出通道配置 */

#endif
    