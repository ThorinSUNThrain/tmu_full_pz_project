/*
 * signal_pin.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#include "main.h"
#include "signal_pin.h"


#ifndef PIN_LOCK_GPIO_Port
#define PIN_LOCK_GPIO_Port GPIOA
#endif

#ifndef PIN_LOCK_Pin
#define PIN_LOCK_Pin  GPIO_PIN_4
#endif

static bool isSignalPinActivated = false;

bool SignalPin_Init(void)
{
  if (HAL_GPIO_ReadPin(PIN_LOCK_GPIO_Port, PIN_LOCK_Pin) == GPIO_PIN_RESET)
  {
    isSignalPinActivated = true;
    return false;
  }
  else
  {
    isSignalPinActivated = false;

  }
  return true;
}

void SignalPin_IRQ_Proc(void)
{

}

bool SignalPin_IsActivated(void)
{
  return (HAL_GPIO_ReadPin(PIN_LOCK_GPIO_Port, PIN_LOCK_Pin) == GPIO_PIN_RESET);
}
