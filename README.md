# 25FuWeiBei_MulitiMedia

嵌入式多媒体播放器固件，基于 **FMSH FM33FK54XX** MCU（ARM Cortex-Star-MC1，48KB RAM，256KB Flash）。

![实物图](pic/pic.jpg)

## 功能

- **MP3 播放** — Helix 定点 MP3 解码器，通过 ES8388 音频编解码器经 I2S 输出
- **WAV 播放与录音** — 支持 PCM WAV 播放，通过 ES8388 ADC 录音到 SD 卡
- **图片浏览** — BMP/JPEG 解码（TJpgDec），显示在 240x320 TFT LCD 上
- **触摸屏 GUI** — FT6336 电容触摸，多页面 UI（主页、音乐列表、播放界面、图片浏览、录音）
- **SD 卡存储** — SPI 模式 SD 卡 + FatFs 文件系统
- **双音频通道** — I2S（ES8388 编解码器）或 DAC（12-bit 单声道），通过 SGMUX 模拟开关切换
- **可选的 FreeRTOS** — 支持 RTOS 多任务（GUI、按键/触摸、调试）或裸机超级循环

## 硬件架构

```
Application (GUI_APP, MP3, WAV, Img_Reader, myfatfs)
    ├─ BSP (LCD, Touch, SDCard, ES8388, PAM8403, SGMUX, Key, LED, IIC_SW)
    ├─ HAL (DMA, I2S, DAC, SPI, UART, Timer, PLL, ADC, I2C)
    ├─ Middleware (FatFs, Helix MP3, TJpgDec, FreeRTOS, TinyUSB)
    └─ FL Peripheral Driver (fm33fk5xx_fl_*.c/h)
            └─ CMSIS-Core + Startup (core_starmc1.h, system_fm33fk5xx.c)
```

## 关键引脚分配

| 外设            | 引脚                                     | 功能               |
| ------------- | -------------------------------------- | ---------------- |
| UART0         | PF0 RX, PF1 TX                         | 调试串口 (115200)    |
| SPI0 (LCD)    | PC0 CS, PB13 SCK, PB14 MISO, PB15 MOSI | 液晶屏              |
| SPI1 (SD卡)    | PA0 CS, PA6 SCK, PA7 MISO, PA5 MOSI    | SD 卡             |
| SPI3 (I2S)    | PC6 MCLK, PC7 SCK, PC8 SD              | 音频 I2S           |
| I2C0 / SW I2C | PA9/PA8 SCL, PA10/PB9 SDA              | ES8388 编解码器 / 触摸 |
| DAC0          | PA2                                    | 模拟音频输出           |
| Key1–Key4     | PE0–PE3                                | 物理按键             |

## 构建系统

两种构建方式，均使用 **ARM Compiler V6.24 (ARMCLANG)**：

| IDE               | 项目文件                                  |
| ----------------- | ------------------------------------- |
| **Keil MDK**      | `IDE/Keil/Project.uvprojx`            |
| **EIDE (VSCode)** | `IDE/EIDE/FM33FK5_AC6/.eide/eide.yml` |

- 链接脚本：`IDE/Keil/FM33FK54XX.sct`（Keil） / `IDE/EIDE/FM33FK5_AC6/FM33FK54XX.sct`（EIDE）
- 编译输出：`IDE/Keil/Objects/` 或 `IDE/EIDE/FM33FK5_AC6/build/Debug/`
- 启用了 MicroLIB 以减少 RAM 开销

## RAM 约束

MCU 仅有 **48KB RAM**。Helix MP3 解码器占用约 **23.2KB 静态 .bss**，加上 PCM 缓冲区（~9KB）和输入缓冲区（~3KB）。EIDE 构建目前剩余约 **4KB**。

修改链接脚本或添加缓冲区时请检查 map 文件的 `RW_RAM` 使用情况。

## FreeRTOS 开关

在 `Src/User/main.c` 中修改：

```c
#define USE_FREERTOS 0   // 裸机模式（默认）
#define USE_FREERTOS 1   // 启用 FreeRTOS
```

切换 RTOS 时需确保 IDE 项目中 FreeRTOS 源文件已包含（Keil：`IncludeInBuild=1`，EIDE：从 `excludeList` 移除）。

## 目录结构

```
├── IDE/
│   ├── Keil/               # Keil MDK 项目
│   ├── EIDE/               # EIDE VSCode 项目
│   └── CMAKE/              # CMake 构建支持
├── Src/
│   ├── Startup/            # 启动文件
│   ├── CMSIS/              # CMSIS 核心
│   ├── Peripheral/         # FL 外设驱动库
│   ├── Middlewares/
│   │   ├── FatFs/          # 文件系统
│   │   ├── helix/          # Helix MP3 解码器
│   │   ├── tjpgd3/         # TJpgDec JPEG 解码器
│   │   ├── FreeRTOS-Kernel/
│   │   └── tinyusb/        # USB 协议栈
│   └── User/
│       ├── Application/    # 应用层（GUI、MP3、WAV、图片浏览）
│       ├── BSP/            # 板级支持包
│       ├── HAL/            # 硬件抽象层
│       └── main.c          # 主入口
```

## 许可

本项目用于 **复旦微电子杯** 竞赛。
