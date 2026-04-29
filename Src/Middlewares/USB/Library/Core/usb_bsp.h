#ifndef __USB_BSP__H__
#define __USB_BSP__H__

// 相对于所用硬件平台的特定API

#include "usb_core.h"
#include "main.h"

#if 0
#define USB_OTG_BSP_DEBUG       DEBUG_PRINT
#else
#define USB_OTG_BSP_DEBUG(format, ...)
#endif

extern USB_OTG_CORE_HANDLE USB_OTG_dev;

void USB_OTG_BSP_Init(USB_OTG_CORE_HANDLE *pdev);
void USB_OTG_BSP_DeInit(USB_OTG_CORE_HANDLE *pdev);
void USB_OTG_BSP_EnableInterrupt(USB_OTG_CORE_HANDLE *pdev);
void USB_OTG_BSP_DisableInterrupt(USB_OTG_CORE_HANDLE *pdev);

void USB_OTG_BSP_uDelay(const uint32_t usec);
void USB_OTG_BSP_mDelay(const uint32_t msec);

#endif
