/*
 * mmc_5983ma_platform.c
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */
#include "stm32g030xx.h"
#include "stm32g0xx_hal.h"
#include "mmc_5983ma_platform.h"
#include "main.h"
#include "f_math.h"
extern UART_HandleTypeDef huart2;

char buffer[256] = {0};

extern I2C_HandleTypeDef hi2c2;
static bool platfom_read_reg (void* bus, uint8_t reg, void* data, size_t len);
static bool platfom_write_reg(void* bus, uint8_t reg, void* data, size_t len);
#define SENSOR_BUS hi2c2
mag_helper_t mag_hlp;
// Include mmc5983 context structure with default values
static mmc5983_ctx_t ctx = {
    .write_reg = platfom_write_reg,
    .read_reg  = platfom_read_reg,
    .handle    = &SENSOR_BUS,
    .sda_gpio  = NULL,
    .scl_gpio  = NULL,
    .sda_pin   = 0,
    .scl_pin   = 0,
    .bw        = MMC5983_CTRL1_BW_2_0MS,
    .use_dma   = false,  
    .dev_id    = 0x00,   
    .cm_freq   = MMC5983_CTRL2_CM_FREQ_50HZ,
    .prd_set   = MMC5983_CTRL2_PRD_SET_1 
};

// Make a global pointer for the mmc5983 context
mmc5983_ctx_t *mmc5983_ctx = &ctx;
    
/* ======================================================================
 * ======================================================================*/
static bool platfom_read_reg(void* bus, uint8_t reg, void* data, size_t len) {
  if(HAL_I2C_Mem_Read(ctx.handle, MMC5983_I2C_ADDRESS, reg,
                   I2C_MEMADD_SIZE_8BIT, data, len, 1000) != HAL_OK)
  {
    return false;
  }

  return true;
}

/* ======================================================================
 * ======================================================================*/
static bool platfom_write_reg(void* bus, uint8_t reg, void* data, size_t len)
{
    if(HAL_I2C_Mem_Write(ctx.handle, MMC5983_I2C_ADDRESS, reg,
                      I2C_MEMADD_SIZE_8BIT, (uint8_t*) data, len, 1000) != HAL_OK)
    {
      return false;
    }

    return true;
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_hal_init(void)
{
    // Set bandwidth according to the sensitivity mode
    ctx.bw = MMC5983_CTRL1_BW_8_0MS;

    // Software reset
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_1,
        &(mmc5983_ctrl1_t){
			.bw         = 0,
			.x_inhibit  = 0,
			.yz_inhibit = 0,
			.reserved   = 0,  
			.sw_rst     = 1
        }, 
        1
    );
    // Delay for 15 ms to let the device to stabilize after reset
    _delay_ms(15);
    
    // Write Control Register 1
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_1,
        &(mmc5983_ctrl1_t){
			.bw         = ctx.bw,
			.x_inhibit  = 0,
			.yz_inhibit = 0,
			.reserved   = 0,  
			.sw_rst     = 0
        }, 
        1
    );

    // Write Control Register 3
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_3,
        &(mmc5983_ctrl3_t){
			.reserved1  = 0, 
			.st_enp     = 0,
			.st_enm     = 0, 
			.reserved2  = 0,
			.spi_3w     = 0,
			.reserved3  = 0	
        },
        1
    );
    
    // Write Control Register 2
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_2,
        &(mmc5983_ctrl2_t){
			.cm_freq    = ctx.cm_freq,
			.cmm_en     = 0,
			.prd_set    = ctx.prd_set,
			.en_prd_set = 0
        },
        1
    );
    
   // Write Control Register 0
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_0,
        &(mmc5983_ctrl0_t){
			.tm_m             = 1, 
			.tm_t             = 0,
			.int_meas_done_en = 0,
			.set              = 1,
			.reset            = 0,	
			.auto_sr_en       = 0,
			.otp_read         = 0,
			.reserved         = 0
        }, 
        1
    );
	
    // Read Device ID and if it isn't valid - return false
    mmc5983_get_dev_id(&ctx.dev_id);
    return (ctx.dev_id == MMC5983_ID);
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_hal_reset(void)
{  
    // Software reset
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_1,
        &(mmc5983_ctrl1_t){
			.bw         = 0,
			.x_inhibit  = 0,
			.yz_inhibit = 0,
			.reserved   = 0,  
			.sw_rst     = 1
        }, 
        1
    );
   // Write Control Register 1
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_1,
        &(mmc5983_ctrl1_t){
			.bw         = ctx.bw,
			.x_inhibit  = 0,
			.yz_inhibit = 0,
			.reserved   = 0,  
			.sw_rst     = 0
        }, 
        1
    );
    // Write Control Register 2
    ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_2,
        &(mmc5983_ctrl2_t){
			.cm_freq    = ctx.cm_freq,
			.cmm_en     = 0,
			.prd_set    = ctx.prd_set,
			.en_prd_set = 0
        },
        1
    );
	
    return true;
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_hal_start_measurement(void)
{
    // Write Control Register 0
    return ctx.write_reg(
        ctx.handle,
        MMC5983_CONTROL_0,
        &(mmc5983_ctrl0_t){
            .tm_m             = 1, 
            .tm_t             = 0,
            .int_meas_done_en = 0,
            .set              = 0,
            .reset            = 0,	
            .auto_sr_en       = 0,
            .otp_read         = 0,
            .reserved         = 0
        }, 
        1
    );
}

/* ======================================================================
 * @brief Calculate exponential average with spike rejection helper function
 * @param raw     - pointer to raw data (to check if data is valid)
 * @param inp     - pointer to input data
 * @param out     - pointer to output data
 * @param acc     - pointer to accumulator
 * @param N_shift - shift value to divide accumulator acc = acc / (2^Na_shift)
 * ======================================================================*/
void mag_calc_exp_avg_spike_reject(int32_t *raw, int32_t *inp, int32_t *out,
                                          int64_t *acc, uint16_t N_shift)
{
    if (*raw > 0) {
        *acc -= *out;
        *acc += *inp;
        *out = *acc >> N_shift;
    }
}

/* ======================================================================
 * @brief Calculate moving average with spike rejection helper function
 *        for accumulating input data
 * @param raw  - pointer to raw data (to check if data is valid)
 * @param inp  - pointer to input data
 * @param out  - pointer to output data
 * @param acc  - pointer to accumulator
 * @param N    - number of samples to average
 * ======================================================================*/
void mag_calc_mov_avg_spike_reject(int32_t *raw, int32_t *inp, int32_t *out, 
                                          int64_t* acc, uint16_t N) 
{
    if (*raw > 0) {
        *acc += *inp;
        *out = *acc / N;
    } else {
        *acc += *out;
    } 
}


void mmc_5983_ma_procesing(void)
{
    static mag_xyz_q31_t prev_mag = {0, 0, 0};
    static mag_xyz_q31_t hpf_out  = {0, 0, 0};
    static mag_xyz_q31_t src_mag  = {0, 0, 0};
    static median_filter_q31_t med_data[3] = {
        {.data = {0,0,0}, .cnt = 0},
        {.data = {0,0,0}, .cnt = 0},
        {.data = {0,0,0}, .cnt = 0},
    };
    if(mmc5983_get_raw())
    {
        median_filter_q31(mmc5983_data_18b.raw.x, &src_mag.x, &med_data[0]);
        median_filter_q31(mmc5983_data_18b.raw.y, &src_mag.y, &med_data[1]);
        median_filter_q31(mmc5983_data_18b.raw.z, &src_mag.z, &med_data[2]);

        /*-------------------------------------------------
            * Apply HPF filter to cut off DC component
            * ------------------------------------------------ */
        const int32_t  beta         = (int32_t)(0.12 * (1 << 15));
        const int32_t  thr          = 25;
        const uint16_t smp2init     = 200;
        const uint16_t smp2reset    = 5;
        const uint16_t smp2recovery = 12;
        /* Declare filter structures */
        static smt_compl_hpf_q31_t smt_x = SMT_COMPL_HPF_CONSTRUCTOR(beta, thr, smp2init, smp2reset, smp2recovery);
        static smt_compl_hpf_q31_t smt_y = SMT_COMPL_HPF_CONSTRUCTOR(beta, thr, smp2init, smp2reset, smp2recovery);
        static smt_compl_hpf_q31_t smt_z = SMT_COMPL_HPF_CONSTRUCTOR(beta, thr, smp2init, smp2reset, smp2recovery);
        /* Declare and process additional variables */
        static int32_t prev_xout = 0, prev_yout = 0, prev_zout = 0;
        int32_t xout = 0, yout = 0, zout = 0;
        int32_t xinp = src_mag.x - (1 << 17);
        int32_t yinp = src_mag.y - (1 << 17);
        int32_t zinp = src_mag.z - (1 << 17);
        /* Process HPF filter */
        smt_compl_hpf_filter_q31(xinp, &xout, &smt_x);
        smt_compl_hpf_filter_q31(yinp, &yout, &smt_y);
        smt_compl_hpf_filter_q31(zinp, &zout, &smt_z);
        /* Set HPF result with zero value spikes workaround */
        const int32_t k_slope = 2000;
        mag_hlp.hpf.x = (mmc5983_data_18b.raw.x > 0 && abs_delta_q31(prev_xout, xout) < k_slope) ? SATURATE_Q15(xout) : 0;
        mag_hlp.hpf.y = (mmc5983_data_18b.raw.y > 0 && abs_delta_q31(prev_yout, yout) < k_slope) ? SATURATE_Q15(yout) : 0;
        mag_hlp.hpf.z = (mmc5983_data_18b.raw.z > 0 && abs_delta_q31(prev_zout, zout) < k_slope) ? SATURATE_Q15(zout) : 0;

        /* Save previous HPF output */
        prev_xout = xout;
        prev_yout = yout;
        prev_zout = zout;

        /*-------------------------------------------------
        * Calculate average (DC component)
        * ------------------------------------------------ */
        static uint16_t Ndc = 0;
        const  uint16_t Ndc_shift = 13;
        static int64_t  dc_acc_x  = 0, dc_acc_y = 0, dc_acc_z = 0;
        /* If device is moving - reset DC component accumulators */
        //    if (sol_ctx.isMoving) {
        //        dc_acc_x = 0;
        //        dc_acc_y = 0;
        //        dc_acc_z = 0;
        //        Ndc = 0;
        //    }
        /* Calculate DC component */
        if (Ndc < (1 << Ndc_shift)) {
            Ndc++;
            /* Update the DC component only if the axis raw data is greater than zero. */
            mag_calc_mov_avg_spike_reject(&mmc5983_data_18b.raw.x, &src_mag.x, &mag_hlp.dc.x, &dc_acc_x, Ndc);
            mag_calc_mov_avg_spike_reject(&mmc5983_data_18b.raw.y, &src_mag.y, &mag_hlp.dc.y, &dc_acc_y, Ndc);
            mag_calc_mov_avg_spike_reject(&mmc5983_data_18b.raw.z, &src_mag.z, &mag_hlp.dc.z, &dc_acc_z, Ndc);
        } else {
            /* Update the DC component only if the axis raw data is greater than zero. */
            mag_calc_exp_avg_spike_reject(&mmc5983_data_18b.raw.x, &src_mag.x, &mag_hlp.dc.x, &dc_acc_x, Ndc_shift);
            mag_calc_exp_avg_spike_reject(&mmc5983_data_18b.raw.y, &src_mag.y, &mag_hlp.dc.y, &dc_acc_y, Ndc_shift);
            mag_calc_exp_avg_spike_reject(&mmc5983_data_18b.raw.z, &src_mag.z, &mag_hlp.dc.z, &dc_acc_z, Ndc_shift);
        }

        /*-------------------------------------------------
        * Apply Savitzky–Golay smoothing for HPF output
        * ------------------------------------------------ */
        CREATE_SG_RING_BUFFER_BY_COEFF_SIZE(static int16_t, sgl_buf_x, 3);
        CREATE_SG_RING_BUFFER_BY_COEFF_SIZE(static int16_t, sgl_buf_y, 3);
        CREATE_SG_RING_BUFFER_BY_COEFF_SIZE(static int16_t, sgl_buf_z, 3);
        static sg_q15_t sgl_x = SG_CONSTRUCTOR(sgl_buf_x, sg_q15_W5_c3);
        static sg_q15_t sgl_y = SG_CONSTRUCTOR(sgl_buf_y, sg_q15_W5_c3);
        static sg_q15_t sgl_z = SG_CONSTRUCTOR(sgl_buf_z, sg_q15_W5_c3);
        int16_t tmpl_x = 0, tmpl_y = 0, tmpl_z = 0;
        sg_q15_push(&sgl_x, mag_hlp.hpf.x, &tmpl_x);
        sg_q15_push(&sgl_y, mag_hlp.hpf.y, &tmpl_y);
        sg_q15_push(&sgl_z, mag_hlp.hpf.z, &tmpl_z);

        /*-------------------------------------------------
        * Calculate the absolute delta along all axes 
        * ------------------------------------------------ */
        mag_hlp.abs.x   = abs_q15(tmpl_x);
        mag_hlp.abs.y   = abs_q15(tmpl_y);
        mag_hlp.abs.z   = abs_q15(tmpl_z);
        mag_hlp.abs.m3d = mag_hlp.abs.x + mag_hlp.abs.y + mag_hlp.abs.z;
//         memset(buffer, 0, 256);
//         sprintf(buffer, "{\"ax\":%d, \"ay\":%d, \"az\":%d, \"mx\":%d, \"my\":%d, \"mz\":%d}\n", 0, 0,  mag_hlp.abs.m3d,
//         mag_hlp.abs.x,  mag_hlp.abs.y, mag_hlp.abs.z);
//         uint16_t size_buf = strlen(buffer);
//         HAL_UART_Transmit(&huart2, buffer, size_buf, 100);
         mmc5983_hal_start_measurement();
    }    
}

void mmc_5983_ma_calibration(MMC5983_CALIBRATION_t* mmc5983_calibration)
{
    for(uint16_t i = 0; i < 1000; i++)
    {
      mmc_5983_ma_procesing();
      HAL_Delay(10);
    }

    mmc5983_calibration->d3data_max = mag_hlp.abs.m3d;
    mmc5983_calibration->d3data_min = mag_hlp.abs.m3d;
    mmc5983_calibration->d3data_ss = 0;
    do
    {
        mmc_5983_ma_procesing();
        /* code */
        mmc5983_calibration->d3data_max = (mag_hlp.abs.m3d > mmc5983_calibration->d3data_max) ? mag_hlp.abs.m3d : mmc5983_calibration->d3data_max;
        mmc5983_calibration->d3data_min = (mag_hlp.abs.m3d < mmc5983_calibration->d3data_min) ? mag_hlp.abs.m3d : mmc5983_calibration->d3data_min;
        mmc5983_calibration->d3data_ss = mmc5983_calibration->d3data_ss + mag_hlp.abs.m3d;
        mmc5983_calibration->data_count++;
        HAL_Delay(10);
    } while (mmc5983_calibration->data_count!=0x400);

    mmc5983_calibration->d3data_ss = mmc5983_calibration->d3data_ss >> 10;        
}
