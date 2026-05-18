/*
 * mmc_5983ma_platform.h
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */

#ifndef INC_MMC_5983MA_PLATFORM_H_
#define INC_MMC_5983MA_PLATFORM_H_

#include "stm32g030xx.h"
#include "mmc_5983ma_reg.h"

/* ================================================================
 *                     User defined constants
 * ================================================================ */

/* ================================================================
 *                         Data types
 * ================================================================ */
typedef struct __attribute__((packed)) {
    /** Component mandatory fields **/
    mmc5983_write_ptr write_reg;
    mmc5983_read_ptr read_reg;
    /** Customizable optional pointer **/
    void *handle;
    /** Hardware pin-out **/
    GPIO_TypeDef *sda_gpio;
    GPIO_TypeDef *scl_gpio;
    uint8_t sda_pin;
    uint8_t scl_pin;
    /** Flags **/
    bool use_dma;
    uint8_t dev_id;
    /** Default values **/
    mmc5983_ctrl1_bw_t bw; 
    mmc5983_ctrl2_cm_freq_t cm_freq;
    mmc5983_ctrl2_prd_set_t prd_set;
} mmc5983_ctx_t;


typedef struct {
     int32_t x;
     int32_t y;
     int32_t z;
} mag_xyz_q31_t;

typedef struct {
     int32_t x;
     int32_t y;
     int32_t z;
     int32_t m3d;
 } mag_4d_t;


 typedef struct {
     int16_t x;
     int16_t y;
     int16_t z;
 } mag_xyz_q15_t;

typedef struct {
    mag_xyz_q15_t hpf;
    mag_4d_t      abs;
    mag_4d_t      dc;
    mag_4d_t      sg;
    #ifdef MAG_ENERGY_ANALISIS
    mag_4d_t      eng;     /* Energy */
    int32_t       delta_eng;
    int32_t       max_eng;
    int32_t       eng_thr;
    bool          engMaxIsCrossed;
    #endif
    int32_t       delta_m3d;
    int32_t       delta_xyz;
    int32_t       max_m3d;
    int32_t       m3d_thr[3];
    int32_t       xyz_thr[3];
    bool          calibration;
    bool          thrIsCrossed[3];
    bool          calibrationIsDone;
    bool          detonationPended;
//    time_t        stabilize_timestamp;
} mag_helper_t;
typedef struct MMC5983_CALIBRATION
{
    int64_t d3data_ss;
    int32_t d3data_max;
    int32_t d3data_min;
    uint16_t data_count;



}MMC5983_CALIBRATION_t;
extern mmc5983_axes_16b_t mmc5983_data_16b;
extern mmc5983_axes_18b_t mmc5983_data_18b;

/* ================================================================
 *                        Private macro
 * ================================================================ */

/* ================================================================
 *                       Functions prototypes
 * ================================================================ */
bool mmc5983_hal_init(void);
bool mmc5983_hal_start_measurement(void);
bool mmc5983_hal_reset(void);
void mag_calc_exp_avg_spike_reject(int32_t *raw, int32_t *inp, int32_t *out,
                                          int64_t *acc, uint16_t N_shift);

void mag_calc_mov_avg_spike_reject(int32_t *raw, int32_t *inp, int32_t *out, 
                                          int64_t* acc, uint16_t N);

void mmc_5983_ma_calibration(MMC5983_CALIBRATION_t* mmc5983_calibration);
#endif /* INC_MMC_5983MA_PLATFORM_H_ */
