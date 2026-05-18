/*
 * lis2dw12_platform.c
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */

#include "main.h"
#include <string.h>
#include <stdio.h>
#include "lis2dw12_reg.h"
#include "lis2dw12_platform.h"
#include <stm32g0xx_hal.h>
/* Private macro -------------------------------------------------------------*/
#define    BOOT_TIME            20 //ms
/* Private variables ---------------------------------------------------------*/
static uint8_t whoamI, rst;
volatile stmdev_ctx_t dev_ctx = {0};
extern I2C_HandleTypeDef hi2c2;
extern UART_HandleTypeDef huart2;
#define SENSOR_BUS hi2c2
/*
 *   WARNING:
 *   Functions declare in this section are defined at the end of this file
 *   and are strictly related to the hardware platform used.
 *
 */
static int32_t lis2dw12_platform_write(void *handle, uint8_t reg, const uint8_t *bufp,
                              uint16_t len);
static int32_t lis2dw12_platform_read(void *handle, uint8_t reg, uint8_t *bufp,
                             uint16_t len);
static void lis2dw12_tx_com( uint8_t *tx_buffer, uint16_t len );
static void lis2dw12_platform_delay(uint32_t ms);



/*
 * @brief  Write generic device register (platform dependent)
 *
 * @param  handle    customizable argument. In this examples is used in
 *                   order to select the correct sensor bus handler.
 * @param  reg       register to write
 * @param  bufp      pointer to data to write in register reg
 * @param  len       number of consecutive register to write
 *
 */
static int32_t lis2dw12_platform_write(void *handle, uint8_t reg, const uint8_t *bufp,
                              uint16_t len)
{
  if(HAL_I2C_Mem_Write(handle, LIS2DW12_I2C_ADD_H, reg,
                    I2C_MEMADD_SIZE_8BIT, (uint8_t*) bufp, len, 1000) != HAL_OK)
  {
    return 1;
  }

  return 0;
}

/*
 * @brief  Read generic device register (platform dependent)
 *
 * @param  handle    customizable argument. In this examples is used in
 *                   order to select the correct sensor bus handler.
 * @param  reg       register to read
 * @param  bufp      pointer to buffer that store the data read
 * @param  len       number of consecutive register to read
 *
 */
static int32_t lis2dw12_platform_read(void *handle, uint8_t reg, uint8_t *bufp,
                             uint16_t len)
{

  if(HAL_I2C_Mem_Read(handle, LIS2DW12_I2C_ADD_H, reg,
                   I2C_MEMADD_SIZE_8BIT, bufp, len, 1000) != HAL_OK)
  {
    return 1;
  }

  return 0;
}

/*
 * @brief  Write generic device register (platform dependent)
 *
 * @param  tx_buffer     buffer to transmit
 * @param  len           number of byte to send
 *
 */
static void lis2dw12_tx_com(uint8_t *tx_buffer, uint16_t len)
{
  HAL_UART_Transmit(&huart2, tx_buffer, len, 1000);
}

/*
 * @brief  platform specific delay (platform dependent)
 *
 * @param  ms        delay in ms
 *
 */
static void lis2dw12_platform_delay(uint32_t ms)
{
  HAL_Delay(ms);
}

/*
 * @brief  platform specific initialization (platform dependent)
 */
bool lis2dw12_platform_init(void)
{
  /* Initialize mems driver interface */
  lis2dw12_reg_t int_route;
  dev_ctx.write_reg = lis2dw12_platform_write;
  dev_ctx.read_reg = lis2dw12_platform_read;
  dev_ctx.mdelay = lis2dw12_platform_delay;
  dev_ctx.handle = &SENSOR_BUS;

  /* Wait sensor boot time */
  lis2dw12_platform_delay(BOOT_TIME);
  /* Check device ID */
  lis2dw12_device_id_get(&dev_ctx, &whoamI);

  if (whoamI != LIS2DW12_ID)
  {
    return false;/* manage here device not found */
  }

    /* Restore default configuration */
  lis2dw12_reset_set(&dev_ctx, PROPERTY_ENABLE);
  uint16_t rst_timeout = 0;
  do {
    lis2dw12_reset_get(&dev_ctx, &rst);
    lis2dw12_platform_delay(1);
    rst_timeout++;
    if(rst_timeout > 60000U)
    {
      return false; 
    }
  } while (rst);

  return true;
}

bool lis2dw12_platform_activity_init(uint8_t _wkup_dur_, uint8_t _sleep_dur_, uint8_t _wkup_threshold_)
{
  /* Set full scale */
  lis2dw12_full_scale_set(&dev_ctx, LIS2DW12_2g);
  /* Configure filtering chain
   * Accelerometer - filter path / bandwidth
   */
  lis2dw12_filter_path_set(&dev_ctx, LIS2DW12_LPF_ON_OUT);
  lis2dw12_filter_bandwidth_set(&dev_ctx, LIS2DW12_ODR_DIV_4);
  /* Configure power mode */
  lis2dw12_power_mode_set(&dev_ctx,
                          LIS2DW12_CONT_LOW_PWR_LOW_NOISE_12bit);
  /* Set wake-up duration
   * Wake up duration event 1LSb = 1 / ODR
   */
  lis2dw12_wkup_dur_set(&dev_ctx, _wkup_dur_);
  /* Set sleep duration
   * Duration to go in sleep mode (1 LSb = 512 / ODR)
   */
  lis2dw12_act_sleep_dur_set(&dev_ctx, _sleep_dur_);
  /* Set Activity wake-up threshold
   * Threshold for wake-up 1 LSB = FS_XL / 64
   */
  lis2dw12_wkup_threshold_set(&dev_ctx, _wkup_threshold_);
  /* Data sent to wake-up interrupt function */
  lis2dw12_wkup_feed_data_set(&dev_ctx, LIS2DW12_HP_FEED);
  /* Config activity / inactivity or stationary / motion detection */
  lis2dw12_act_mode_set(&dev_ctx, LIS2DW12_DETECT_ACT_INACT);
  /* Enable activity detection interrupt */
  lis2dw12_reg_t int_route;
  lis2dw12_pin_int1_route_get(&dev_ctx, &int_route.ctrl4_int1_pad_ctrl);
  int_route.ctrl4_int1_pad_ctrl.int1_wu = PROPERTY_ENABLE;
  lis2dw12_pin_int1_route_set(&dev_ctx, &int_route.ctrl4_int1_pad_ctrl);
  /* Set Output Data Rate */
  lis2dw12_data_rate_set(&dev_ctx, LIS2DW12_XL_ODR_200Hz);
}


bool lis2dw12_platform_is_activity(void)
{
  lis2dw12_all_sources_t all_source;
  /* Read status register */
  lis2dw12_all_sources_get(&dev_ctx, &all_source);

  /* Check if Activity/Inactivity events */
  if (all_source.wake_up_src.sleep_state_ia) {
//    snprintf((char *)tx_buffer, sizeof(tx_buffer), "Inactivity Detected\r\n");
//    tx_com(tx_buffer, strlen((char const *)tx_buffer));
    return false;
  }

  if (all_source.wake_up_src.wu_ia) {
//    snprintf((char *)tx_buffer, sizeof(tx_buffer), "Activity Detected\r\n");
//    tx_com(tx_buffer, strlen((char const *)tx_buffer));
    return true;
  }
  return false; 
}


