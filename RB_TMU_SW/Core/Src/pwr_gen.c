/*
 * pwr_gen.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#include "pwr_gen.h"
#include "CFG_FILE.h"
static bool isPwrGenStarted = false;

static LimitsPowerGen_t limitsPowerGen = {.min_limit = CAP_VOLTAGE_L_LIMIT_eMATCH,
  .max_limit = CAP_VOLTAGE_H_LIMIT_eMATCH};

void PwrGen_SetLimits(uint16_t min, uint16_t max)
{
  limitsPowerGen.min_limit = min;
  limitsPowerGen.max_limit = max;
}

uint16_t PwrGen_GetMinLimit(void)
{
  return limitsPowerGen.min_limit;
}

uint16_t PwrGen_GetMaxLimit(void)
{
  return limitsPowerGen.max_limit;
}

bool PwrGen_Init(void)
{
  isPwrGenStarted = false;
  TIM14->CCR1 = 0;
  bool ret_val = (HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1) == HAL_OK);
  HAL_TIM_Base_MspDeInit(&htim14);
  return ret_val;
}

bool PwrGen_Enable(void)
{
  HAL_TIM_Base_MspInit(&htim14);
  HAL_TIM_MspPostInit(&htim14);
  TIM14->CCR1 = 5;
  isPwrGenStarted = true;
  return  (HAL_TIM_PWM_Start(&htim14, TIM_CHANNEL_1) == HAL_OK);
}

bool PwrGen_Disable(void)
{
  TIM14->CCR1 = 0;
  isPwrGenStarted = false;
  bool ret_val = (HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1) == HAL_OK);
  HAL_TIM_Base_MspDeInit(&htim14);

  return ret_val;
}

bool PwrGen_IsStarted(void)
{
  return isPwrGenStarted;
}
