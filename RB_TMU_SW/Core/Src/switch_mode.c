/*
 * switch_mode.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */


#include "switch_mode.h"
#include "main.h"
#include <stdbool.h>

static TYPE_WORK_MODE_t work_type = ACC;

void  SwitchMode_SetWorkModeACC()
{
  work_type = ACC;
}

void  SwitchMode_SetWorkModeMAG()
{
  work_type = MAG;
}

TYPE_WORK_MODE_t  SwitchMode_GetWorkMode(void)
{
  return work_type;
}

bool  SwitchMode_GET(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /*Configure GPIO pin : PIN_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


  if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_15) == GPIO_PIN_SET)
  {
      return true;
  }
  return false;
}
