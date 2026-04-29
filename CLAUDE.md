# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Embedded MP3/WAV music player + photo viewer for the 复旦微电子杯 competition. Targets **FM33FK54X** MCU (Star-MC1 core, 256KB Flash, 48KB RAM, 72MHz). Touchscreen GUI on 240x320 TFT LCD + physical buttons for debug control.

## Build System

Two IDE projects, both use ARMCLANG V6.24 (AC6):

| IDE           | Project file                          |
| ------------- | ------------------------------------- |
| Keil MDK      | `IDE/Keil/Project.uvprojx`            |
| EIDE (VSCode) | `IDE/EIDE/FM33FK5_AC6/.eide/eide.yml` |

- **Scatter file** (linker): `IDE/Keil/FM33FK54XX.sct` (Keil) or `IDE/EIDE/FM33FK5_AC6/FM33FK54XX.sct` (EIDE). Both define `__RAM_SIZE 0xC000`, `__STACK_SIZE`, `__HEAP_SIZE`. Stack+heap are carved out of the top of RAM; `__RW_SIZE = __RAM_SIZE - __STACK_SIZE - __HEAP_SIZE` for the RW/ZI region.
- **Build output**: `.hex` and `.axf` in `IDE/Keil/Objects/` or `IDE/EIDE/FM33FK5_AC6/build/Debug/`.
- **MicroLIB** is enabled in both builds — reduces C library RAM overhead.
- **EIDE exclueList** in `eide.yml` controls which FreeRTOS files compile. Currently FreeRTOS-Kernel is excluded.

## Architecture

```
Application (GUI_APP, MP3, WAV, Img_Reader, myfatfs)
    ├─ BSP (LCD, Touch, SDCard, ES8388, PAM8403, SGMUX, Key, LED, IIC_SW)
    ├─ HAL (DMA, I2S, DAC, SPI, UART, Timer, PLL)
    ├─ Middleware (FatFs, Helix MP3, TJpgDec, FreeRTOS*, USB)
    └─ FL Peripheral Driver (fm33fk5xx_fl_*.c/h)
            └─ CMSIS-Core + Startup (core_starmc1.h, system_fm33fk5xx.c)
```

### Audio subsystem

Two output paths, switched by **SGMUX** analog mux:

- **I2S** (default, 16-bit stereo): Helix decode → I2S TX DMA (SPI3, CH4) → ES8388 codec → SGMUX → PAM8403 → speaker
- **DAC** (12-bit mono fallback): Helix decode → DAC DMA (CH0) → SGMUX → PAM8403 → speaker

WAV playback shares the same DMA/I2S pipeline. WAV recording: mic → ES8388 ADC → I2S RX DMA (CH5) → FatFS write.

### Key modules

| Module                               | Purpose                                                                 |
| ------------------------------------ | ----------------------------------------------------------------------- |
| `Src/User/main.c`                    | Entry point. `USE_FREERTOS` macro toggles RTOS vs bare-metal `while(1)` |
| `Src/User/Application/Src/MP3.c`     | MP3 state machine. Helix decoder, double-buffered PCM output            |
| `Src/User/Application/Src/WAV.c`     | WAV play/record state machine                                           |
| `Src/User/Application/Src/GUI_APP.c` | Touch GUI state machine (Mainpage→Music_List→Music_Play, etc.)          |
| `Src/User/BSP/Src/LCD.c`             | 240x320 SPI LCD primitives, HZK16 Chinese font rendering                |
| `Src/User/BSP/Src/Touch_ft6336.c`    | FT6336 capacitive touch (I2C)                                           |
| `Src/User/HAL/Src/HAL_DMA.c`         | DMA dispatcher — routes ISR callbacks to WAV or MP3                     |
| `Src/User/HAL/Src/HAL_Timer.c`       | GPTIM0 (1ms tick), BSTIM16 (DAC sample rate)                            |
| `Src/Middlewares/helix/`             | Helix fixed-point MP3 decoder. **All buffers are static** (no malloc)   |
| `Src/Middlewares/FatFs/`             | FatFs with read+write enabled                                           |
| `Src/User/Application/Src/myfatfs.c` | FatFs wrappers, SD card ops, file search                                |

## RAM Constraints (Critical)

MCU has **48KB total RAM**. The Helix MP3 decoder uses **~23.2KB of static .bss** (IMDCTInfo, SubbandInfo, HuffmanInfo, etc.) plus application PCM buffers (~9KB for stereo) and input buffer (~3KB). The EIDE build currently has **~4KB remaining** in RW_RAM.

When modifying scatter files or adding buffers:

- Check the map file (`build/Debug/FM33FK5.map`) for `RW_RAM` actual vs max
- `Total RW Size` at the bottom of the map = RW Data + ZI Data
- The scatter formula: `__RW_SIZE = __RAM_SIZE(0xC000) - __STACK_SIZE - __HEAP_SIZE`
- EIDE scatter uses `__STACK_SIZE=0x0F00, __HEAP_SIZE=0x10` — don't increase without trimming elsewhere
- Helix decoder does NOT use heap (static buffers in `buffers.c`), so `__HEAP_SIZE` can be small
- 

## FreeRTOS Toggle

`USE_FREERTOS 0` in `main.c` selects bare-metal `while(1)`. Both IDE projects must also exclude FreeRTOS source files from compilation:

- **Keil**: FreeRTOS group has `<IncludeInBuild>0</IncludeInBuild>` in `.uvprojx`
- **EIDE**: `../../../Src/Middlewares/FreeRTOS-Kernel` in `eide.yml` `excludeList`

When `USE_FREERTOS 1`, restore both code paths AND remove the exclusion.

## Pin Mapping (key)

| Peripheral           | Pins                                           | Alt Function |
| -------------------- | ---------------------------------------------- | ------------ |
| UART0 (debug)        | PF0 RX, PF1 TX                                 | —            |
| SPI0 (LCD)           | PC0 CS, PB13 SCK, PB14 MISO, PB15 MOSI         | —            |
| SPI1 (SD card)       | PA0 CS, PA6 SCK, PA7 MISO, PA5 MOSI            | —            |
| SPI3 (I2S audio)     | PC6 MCLK, PC7 SCK, PC8 SD                      | —            |
| I2C0 (ES8388)        | PA9 SCL, PA10 SDA (HW) / PB8 SCL, PB9 SDA (SW) | —            |
| GPTIM0 (1ms tick)    | Internal                                       | —            |
| BSTIM16 (DAC timing) | Internal                                       | —            |
| DAC0 (SW audio out)  | PA2                                            | —            |
| Key1–Key4            | PE0, PE1, PE2, PE3                             | GPIO input   |
| LED0, LED1           | PC9, PC10                                      | GPIO output  |
| PAM8403 mute         | PC15                                           | GPIO output  |
