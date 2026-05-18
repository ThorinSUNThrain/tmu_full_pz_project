/*
 * adc.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_ADC_H_
#define INC_ADC_H_

#include "main.h"
#include <stdbool.h>

extern ADC_HandleTypeDef hadc1;

#if 0
#define VREFINT_CAL_ADDR                   ((uint16_t*) (0x1FFF75AAUL)) /* Internal voltage reference, address of
                                           parameter VREFINT_CAL: VrefInt ADC raw data acquired at temperature 30 DegC
                                           (tolerance: +-5 DegC), Vref+ = 3.0 V (tolerance: +-10 mV). */
#define VREFINT_CAL_VREF                   ( 3000UL)                    /* Analog voltage reference (Vref+) value
                                           with which VrefInt has been calibrated in production
                                           (tolerance: +-10 mV) (unit: mV). */
/* Temperature sensor */
#define TEMPSENSOR_CAL1_ADDR               ((uint16_t*) (0x1FFF75A8UL)) /* Address of parameter TS_CAL1: On STM32G0,
                                           temperature sensor ADC raw data acquired at temperature  30 DegC
                                           (tolerance: +-5 DegC), Vref+ = 3.0 V (tolerance: +-10 mV). */
#define TEMPSENSOR_CAL2_ADDR               ((uint16_t*) (0x1FFF75CAUL)) /* Address of parameter TS_CAL2: On STM32G0,
                                           temperature sensor ADC raw data acquired at temperature 130 DegC
                                           (tolerance: +-5 DegC), Vref+ = 3.0 V (tolerance: +-10 mV). */
#define TEMPSENSOR_CAL1_TEMP               (( int32_t)   30)            /* Temperature at which temperature sensor
                                           has been calibrated in production for data into TEMPSENSOR_CAL1_ADDR
                                           (tolerance: +-5 DegC) (unit: DegC). */
#define TEMPSENSOR_CAL2_TEMP               (( int32_t)  130)            /* Temperature at which temperature sensor
                                           has been calibrated in production for data into TEMPSENSOR_CAL2_ADDR
                                           (tolerance: +-5 DegC) (unit: DegC). */
#define TEMPSENSOR_CAL_VREFANALOG          ( 3000UL)                    /* Analog voltage reference (Vref+) value
                                           with which temperature sensor has been calibrated in production
                                           (tolerance: +-10 mV) (unit: mV). */


extern ADC_HandleTypeDef hadc1;
uint32_t r_single_int_channel_ADC(uint32_t channel);
float calculate_MCU_vcc();
uint16_t r_supply_current(uint16_t mcu_vcc);

#endif

enum ADC_SENSORS
{
  ADC_SENSORS_CAPACITOR_VOLTAGE = 0,
  ADC_SENSORS_MIC = 1,
  ADC_SENSOR_VREF_INT = 2,
  ADC_SENSOR_VBAT = 3,
  ADC_NBR_CH,

};

bool ADC_Init(void);
bool ADC_UpdateData(void);
uint16_t ADC_GetCapacitorVoltage(void);
uint16_t ADC_GetDetAvalible(void);
uint16_t ADC_GetMicData(void);
uint16_t ADC_GetTempSensor(void);
uint16_t ADC_GetVrefint(void);
uint16_t ADC_GetVBAT(void);
 void ADC_CapacitorDivEnable(void);
 void ADC_CapacitorDivDisable(void);


#endif /* INC_ADC_H_ */
