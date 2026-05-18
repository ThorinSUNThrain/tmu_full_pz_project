/*
 * adc.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */
#include "main.h"
#include "adc.h"
#include "CFG_FILE.h"
#include <stm32g0xx_hal_adc.h>
#include <math.h>

#define I2C_TIME_OUT 100U

#ifndef CAP_DIV_EN_GPIO_Port
#define CAP_DIV_EN_GPIO_Port GPIOA
#endif

#ifndef CAP_DIV_EN_Pin
#define CAP_DIV_EN_Pin  GPIO_PIN_0
#endif

void ADC_CapacitorDivEnable(void)
{
  HAL_GPIO_WritePin(CAP_DIV_EN_GPIO_Port, CAP_DIV_EN_Pin, GPIO_PIN_SET);
}

void ADC_CapacitorDivDisable(void)
{
  HAL_GPIO_WritePin(CAP_DIV_EN_GPIO_Port, CAP_DIV_EN_Pin, GPIO_PIN_RESET);
}

static uint16_t AD_RES[ADC_NBR_CH] = {0};
ADC_ChannelConfTypeDef ADC_CH_Cfg = {0};
const uint32_t ADC_Channels[ADC_NBR_CH] =
{
  ADC_CHANNEL_5,
  ADC_CHANNEL_8,
  ADC_CHANNEL_VREFINT,
  ADC_CHANNEL_VBAT
};

bool ADC_Init(void)
{
  ADC_CH_Cfg.Rank =  ADC_REGULAR_RANK_1;
  ADC_CH_Cfg.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if(HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK)
  {
    return false;
  }
  ADC_UpdateData();
  if (ADC_GetCapacitorVoltage() > ADC_MIN_NOISE)
  {
    return false;
  }

  return true;
}

bool ADC_UpdateData(void)
{
  ADC_CapacitorDivEnable();
  for(uint8_t i = 0; i < ADC_NBR_CH; i++)
  {
    ADC_CH_Cfg.Channel = ADC_Channels[i];        // Select The ADC Channel [i]
    HAL_ADC_ConfigChannel(&hadc1, &ADC_CH_Cfg); // Configure The Selected ADC Channel
    if(HAL_ADC_Start(&hadc1) != HAL_OK) // Start ADC Conversion @ Selected Channel
    {
      return false;
    }
    if(HAL_ADC_PollForConversion(&hadc1, 100) != HAL_OK)         // Poll The ADC Channel With TimeOut = 1mSec
    {
      return false;
    }
    AD_RES[i] = HAL_ADC_GetValue(&hadc1);         // Read The ADC Conversion Result
  }

  HAL_ADC_Stop(&hadc1);
  ADC_CapacitorDivDisable();
  return true;
}

uint16_t ADC_GetCapacitorVoltage(void)
{
  return AD_RES[ADC_SENSORS_CAPACITOR_VOLTAGE];
}

uint16_t ADC_GetDetAvalible(void)
{
  //return AD_RES[ADC_SENSORS_DET_AVALIBLE];
}

uint16_t ADC_GetMicData(void)
{
  //return AD_RES[ADC_SENSOR_MIC_DATA];
}

uint16_t ADC_GetTempSensor(void)
{
  //return AD_RES[ADC_SENSOR_TEMP_DATA];
}

uint16_t ADC_GetVrefint(void)
{
  return AD_RES[ADC_SENSOR_VREF_INT];
}

uint16_t ADC_GetVBAT(void)
{
  return AD_RES[ADC_SENSOR_VBAT];
}
