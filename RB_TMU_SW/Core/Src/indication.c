/*
 * indication.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */
#include "indication.h"
#include "stm32g030xx.h"
#include "CFG_FILE.h"

#ifndef LED1_GPIO_Port
#define LED1_GPIO_Port GPIOB
#endif

#ifndef LED1_Pin
#define LED1_Pin  GPIO_PIN_3
#endif


#ifndef LED2_GPIO_Port
#define LED1_GPIO_Port GPIOB
#endif

#ifndef LED2_Pin
#define LED1_Pin  GPIO_PIN_7
#endif

const MelodyInfoType_t MelodyInfo_StartUp[] =
{
  {.freq = 165, .duration = 100},
  {.freq = 130, .duration = 100},
  {.freq = 261, .duration = 100},
  {.freq = 523, .duration = 100},
  {.freq = 1046, .duration = 100},
  {.freq = 2093, .duration = 100},
  {.freq = 4186, .duration = 100}
};

const uint8_t MelodyInfo_StartUpSize = sizeof(MelodyInfo_StartUp)/ sizeof(MelodyInfo_StartUp[0]);

const MelodyInfoType_t MelodyInfo_Alarm[] =
{
  {.freq = 4186, .duration = 500},
  {.freq = 165, .duration = 1000},
  {.freq = 4186, .duration = 500},
  {.freq = 165, .duration = 1000}
};

const uint8_t MelodyInfo_AlarmSize = sizeof(MelodyInfo_Alarm)/ sizeof(MelodyInfo_Alarm[0]);

static void Sound_Tone(uint32_t Frequency, uint32_t Duration)
{
  TIM3->ARR = (1000000UL / Frequency) - 1; // Set The PWM Frequency
  TIM3->CCR1 = (TIM3->ARR >> 1); // Set Duty Cycle 50%
  HAL_Delay(Duration); // Wait For The Tone Duration
}
static void Sound_NoTone(void)
{
  TIM3->CCR1 = 0; // Set Duty Cycle 0%
}


void Indication_SoundEnable(void)
{
  Sound_NoTone();
  HAL_TIM_Base_MspInit(&htim3);
  HAL_TIM_MspPostInit(&htim3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  TIM3->ARR = (1000000UL / 2093U) - 1; // Set The PWM Frequency
  TIM3->CCR1 = (TIM3->ARR >> 1); // Set Duty Cycle 50%
}

void Indication_SoundDisable(void)
{
  Sound_NoTone();
  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
  HAL_TIM_Base_MspDeInit(&htim3);
}

bool Indication_Init(void)
{
  Indication_Led1Enable();
  Indication_Led2Enable();
  return true;
}

void Indication_Led1Enable(void)
{
  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
}

void Indication_Led1Disable(void)
{
  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
}

void Indication_Led1Toggle(void)
{
  HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
}

void Indication_Led2Enable(void)
{
  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
}

void Indication_Led2Disable(void)
{
  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
}

void Indication_Led2Toggle(void)
{
  HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
}

void Indication_SoundAlarm(void)
{
  Sound_NoTone();
  HAL_TIM_Base_MspInit(&htim3);
  HAL_TIM_MspPostInit(&htim3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  for(uint8_t idx = 0; idx < MelodyInfo_AlarmSize; idx++)
  {
    Sound_Tone(MelodyInfo_Alarm[idx].freq, MelodyInfo_Alarm[idx].duration);
  }
  Sound_NoTone();
  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
  HAL_TIM_Base_MspDeInit(&htim3);
}

void Indication_SoundStartUp(void)
{
  Sound_NoTone();
  HAL_TIM_Base_MspInit(&htim3);
  HAL_TIM_MspPostInit(&htim3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  for(uint8_t idx = 0; idx < MelodyInfo_StartUpSize; idx++)
  {
    Sound_Tone(MelodyInfo_StartUp[idx].freq, MelodyInfo_StartUp[idx].duration);
  }
  Sound_NoTone();
  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
  HAL_TIM_Base_MspDeInit(&htim3);
}

const MelodyInfoType_t MelodyInfo_DownFall[] =
{
  {.freq = 1000	, .duration = 100},
  {.freq = 1500, .duration = 100},
  {.freq = 500, .duration = 500},
  {.freq = 100, .duration = 10},
  {.freq = 50, .duration = 200},
  {.freq = 40, .duration = 300},
  {.freq = 60, .duration = 100},
  {.freq = 50, .duration = 100},
};

const uint8_t MelodyInfo_DownFallSize = sizeof(MelodyInfo_DownFall)/ sizeof(MelodyInfo_DownFall[0]);

void Indication_SoundDownFall(void)
{
  Sound_NoTone();
  HAL_TIM_Base_MspInit(&htim3);
  HAL_TIM_MspPostInit(&htim3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  for(uint8_t idx = 0; idx < MelodyInfo_DownFallSize; idx++)
  {
    Sound_Tone(MelodyInfo_DownFall[idx].freq, MelodyInfo_DownFall[idx].duration);
  }
  Sound_NoTone();
  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
  HAL_TIM_Base_MspDeInit(&htim3);
}
