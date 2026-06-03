#ifndef __MODULE_BURN_FIR_H__
#define __MODULE_BURN_FIR_H__

#define  BURN_FIR_BUF_SIZE   (400)

#include "tool_config.h"


void vModuleBurnFirSaveIntDataToFifo(uint8_t data);
void vModuleBurnFirClearFifo(void);
int vModuleBurnFirGetFifoCount(void);
uint8_t vModuleBurnFirGetFifoDat(void);

#endif