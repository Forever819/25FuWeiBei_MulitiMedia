#include "usbd_usr.h"
#include "main.h"

// 用户回调函数
USBD_Usr_cb_TypeDef USR_cb = {
    USBD_USR_Init,
    USBD_USR_DeviceReset,
    USBD_USR_DeviceConfigured,
    USBD_USR_DeviceSuspended,
    USBD_USR_DeviceResumed,

    USBD_USR_DeviceConnected,
    USBD_USR_DeviceDisconnected,
    
    USBD_USR_DeviceException,
};


/**
* @brief  USBD_USR_Init 
*         Displays the message by Debug for USB initialization
* @param  None
* @retval None
*/
void USBD_USR_Init(void)
{
    printf("USBD_USR_Init\r\n");
}

/**
* @brief  USBD_USR_DeviceReset 
*         Displays the message by Debug on device Reset Event 
* @param  speed : device speed
* @retval None
*/
void USBD_USR_DeviceReset(uint8_t speed)
{
    printf("USBD_USR_DeviceReset\r\n");
}


/**
* @brief  USBD_USR_DeviceConfigured
*         Displays the message by Debug on device configuration Event
* @param  None
* @retval Status
*/
void USBD_USR_DeviceConfigured(void)
{
    printf("USBD_USR_DeviceConfigured\r\n");
}

/**
* @brief  USBD_USR_DeviceSuspended 
*         Displays the message by Debug on device suspend Event
* @param  None
* @retval None
*/
void USBD_USR_DeviceSuspended(void)
{
    printf("USBD_USR_DeviceSuspended\r\n");
}


/**
* @brief  USBD_USR_DeviceResumed 
*         Displays the message by Debug on device resume Event
* @param  None
* @retval None
*/
void USBD_USR_DeviceResumed(void)
{
    printf("USBD_USR_DeviceResumed\r\n");
}


/**
* @brief  USBD_USR_DeviceConnected
*         Displays the message by Debug on device connection Event
* @param  None
* @retval Status
*/
void USBD_USR_DeviceConnected(void)
{
    printf("USBD_USR_DeviceConnected\r\n");
}


/**
* @brief  USBD_USR_DeviceDisonnected
*         Displays the message by Debug on device disconnection Event
* @param  None
* @retval Status
*/
void USBD_USR_DeviceDisconnected(void)
{
    printf("USBD_USR_DeviceDisconnected\r\n");
}

/**
* @brief  USBD_USR_DeviceException
*         Displays the message by Debug on device exception Event
* @param  None
* @retval Status
*/
void USBD_USR_DeviceException(uint32_t code)
{
    printf("USBD_USR_DeviceException: %08x\r\n\r\n", code);
}

void USBD_USR_DeviceHandle(void *pdev)
{
    USB_OTG_CORE_HANDLE *device = pdev;
	
    printf("USBD_USR_DeviceHandle\r\n");
    
    printf("pDev->CFG\r\n");
    printf("CoreID: %d\r\n", device->cfg.coreID);
    printf("EndPoints: %d\r\n", device->cfg.dev_endpoints);
    printf("LowPower: %d\r\n", device->cfg.low_power);
    printf("MPS: %d\r\n", device->cfg.mps);
    printf("Speed: %d\r\n", device->cfg.speed);
    printf("FIFO Size: %d\r\n", device->cfg.TotalFifoSize);
    
    printf("pDev->DEV\r\n");
    printf("Config: %d\r\n", device->dev.device_config);
    printf("State: %d\r\n", device->dev.device_state);
    printf("Status: %d\r\n", device->dev.device_status);
    printf("Old Status: %d\r\n", device->dev.device_old_status);
    printf("Address: %d\r\n", device->dev.device_address);
    printf("Connection Status: %d\r\n", device->dev.connection_status);
    printf("Test Mode: %d\r\n", device->dev.test_mode);
    printf("Remote Wakeup: %d\r\n", device->dev.DevRemoteWakeup);
    
    printf("");
}
