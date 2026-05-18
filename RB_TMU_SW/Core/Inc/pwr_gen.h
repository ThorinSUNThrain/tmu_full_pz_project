/*
 * pwr_gen.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_PWR_GEN_H_
#define INC_PWR_GEN_H_

#include <stdbool.h>
#include "main.h"
typedef struct LimitsPowerGen
{
  uint16_t min_limit;
  uint16_t max_limit;
}LimitsPowerGen_t;

extern TIM_HandleTypeDef htim14;
bool PwrGen_Init(void);
bool PwrGen_Enable(void);
bool PwrGen_Disable(void);
float PwrGen_GetOutVoltage(void);
bool PwrGen_IsStarted(void);
void PwrGen_SetLimits(uint16_t min, uint16_t max);
uint16_t PwrGen_GetMinLimit(void);
uint16_t PwrGen_GetMaxLimit(void);


#endif /* INC_PWR_GEN_H_ */
