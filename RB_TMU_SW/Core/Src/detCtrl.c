/*
 * detCtrl.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#include "detCtrl.h"
#include "main.h"
#include "CFG_FILE.h"


#ifndef DET_EN_GPIO_Port
#define DET_EN_GPIO_Port GPIOA
#endif

#ifndef DET_EN_Pin
#define DET_EN_Pin  GPIO_PIN_3
#endif


#ifndef PIN_EN_GPIO_Port
#define PIN_EN_GPIO_Port GPIOA
#endif

#ifndef PIN_EN_Pin
#define PIN_EN_Pin  GPIO_PIN_1
#endif

static uint8_t det_delay = 0;

static DET_EXE_RUN_STATES_t det_state = DET_ENABLE;

bool DETeMatchShunt_Enable(void)
{
  HAL_GPIO_WritePin(PIN_EN_GPIO_Port, PIN_EN_Pin, GPIO_PIN_SET);
  return true;
}

bool DETeMatchShunt_Disable(void)
{
  HAL_GPIO_WritePin(PIN_EN_GPIO_Port, PIN_EN_Pin, GPIO_PIN_RESET);
  return true;
}

bool Det_Init(void)
{
  HAL_GPIO_WritePin(DET_EN_GPIO_Port, DET_EN_Pin, GPIO_PIN_RESET);
  return true;
}

bool Det_Enable(void)
{
  HAL_GPIO_WritePin(DET_EN_GPIO_Port, DET_EN_Pin, GPIO_PIN_SET);
  return true;
}

bool Det_Disable(void)
{
  HAL_GPIO_WritePin(DET_EN_GPIO_Port, DET_EN_Pin, GPIO_PIN_RESET);
  return true;
}

bool Det_IsConnected(void)
{

}

void Det_ReInitState(void)
{
  det_state = DET_ENABLE;
}

DET_EXE_RUN_STATES_t Det_ExeRun(void)
{
  switch(det_state)
  {
    case DET_ENABLE:
      Det_Enable();
      det_state = DET_DELAY;
      break;
    case DET_DELAY:
      HAL_Delay(3000);
      det_state = DET_DISABLE;
      break;
    case DET_DISABLE:
      Det_Disable();
      det_state = DET_DONE;
      break;
    case DET_DONE:
      break;
  }
  return det_state;
}

bool Det_Check(void)
{
  return true;
}

