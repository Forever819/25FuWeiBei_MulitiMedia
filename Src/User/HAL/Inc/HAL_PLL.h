#include "fm33fk5xx_fl.h"


void RCC_PLL_ConfigDomain_SYS(uint32_t Source, uint32_t PLL_R, uint32_t PLL_DB);

void RCHFInit(uint32_t RCHFclock);
uint32_t SelRCHFToPLL(uint32_t rchf, uint32_t PLLclock);

void XTHFInit(void);
uint32_t SelXTHFToPLL(uint32_t XTHFpsc, uint32_t PLLclock);
