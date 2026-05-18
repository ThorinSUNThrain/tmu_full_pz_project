/*!
 * mmc5983.c
 *
 * Created: 12.12.2024
 *  Author: Cron UA
 */
#include "mmc_5983ma_platform.h"
#include "f_math.h"

extern mmc5983_ctx_t *mmc5983_ctx;
static int16_t mmc5983_sensivity_factor = 16;
mmc5983_axes_16b_t mmc5983_data_16b;
mmc5983_axes_18b_t mmc5983_data_18b;

/* ======================================================================
 * ======================================================================*/
void mmc5983_set_sensivity_factor(bool res_18b) {
    mmc5983_sensivity_factor = (int16_t)MMC5983_18B_COUNTS_PER_G;
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_get_raw(void) 
{
    // Raw data temporary structure
    uint8_t buf[7] = {0};
    mmc5983_axes_raw_q31_t raw_18b = {0};
    mmc5983_axes_raw_q15_t raw_16b = {0};
    
    // Read raw data from the device
    if (mmc5983_ctx->read_reg(mmc5983_ctx->handle, MMC5983_XOUT_0, buf, 7)) {
		/* Shift bytes into values */
        int32_t x16 = ((int32_t)buf[0] << 8) | buf[1];
        int32_t y16 = ((int32_t)buf[2] << 8) | buf[3];
        int32_t z16 = ((int32_t)buf[4] << 8) | buf[5];

        int32_t x18 = (x16 << 2) | ((buf[6] >> 6) & 0x03);
        int32_t y18 = (y16 << 2) | ((buf[6] >> 4) & 0x03);
        int32_t z18 = (z16 << 2) | ((buf[6] >> 2) & 0x03);
        
        // Convert to signed 18-bit values
        raw_18b.x = x18;
        raw_18b.y = y18;
        raw_18b.z = z18;
        
        // Convert to signed 16-bit values
        raw_16b.x = (int16_t)(x16 - (1 << 15));
        raw_16b.y = (int16_t)(y16 - (1 << 15));
        raw_16b.z = (int16_t)(z16 - (1 << 15));

        // Update data
        mmc5983_data_18b.raw = raw_18b;
        mmc5983_data_16b.raw = raw_16b;
        
        // Return success
        return true;
    } 
    
    // Return failure
    return false;
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_get_flt(void) 
{
    // Read raw data from the device and convert it to float
    if (mmc5983_get_raw()) {
        const float k = GAUSS_TO_uT / MMC5983_18B_COUNTS_PER_G;
        mmc5983_data_18b.real.x = (float)mmc5983_data_18b.raw.x * k;
        mmc5983_data_18b.real.y = (float)mmc5983_data_18b.raw.y * k;
        mmc5983_data_18b.real.z = (float)mmc5983_data_18b.raw.z * k;
        // Return success
        return true;
    }
    
    // Return failure
    return false;
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_get_dev_id(uint8_t *pId) {
    return mmc5983_ctx->read_reg(mmc5983_ctx->handle, MMC5983_PRODUCT_ID, pId, 1);
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_send_set(void)
{
    // Send Set operation to the Control Register 0
    return mmc5983_ctx->write_reg(
        mmc5983_ctx->handle,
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
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_send_reset(void)
{
    // Send Set operation to the Control Register 0
    return mmc5983_ctx->write_reg(
        mmc5983_ctx->handle,
        MMC5983_CONTROL_0,
        &(mmc5983_ctrl0_t){
			.tm_m             = 1, 
			.tm_t             = 0,
			.int_meas_done_en = 0,
			.set              = 0,
			.reset            = 1,	
			.auto_sr_en       = 0,
			.otp_read         = 0,
			.reserved         = 0
        }, 
        1
    );
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_start_measurement(void)
{
    mmc5983_ctrl0_t ctrl0 = {0};
    if (mmc5983_ctx->read_reg(mmc5983_ctx->handle, MMC5983_CONTROL_0, &ctrl0, 1) == false)
        return false;
    ctrl0.tm_m = 1;
    // Write Control Register 0
    return mmc5983_ctx->write_reg(mmc5983_ctx->handle, MMC5983_CONTROL_0, &ctrl0, 1);
}

/* ======================================================================
 * ======================================================================*/
bool mmc5983_st_feature_toggle(const bool pos, const bool neg) 
{
    // Write Control Register 3
    return mmc5983_ctx->write_reg(
        mmc5983_ctx->handle,
        MMC5983_CONTROL_3,
        &(mmc5983_ctrl3_t){
            .reserved1 = 0,
            .st_enp    = (const uint8_t)(pos & 0x01),
            .st_enm    = (const uint8_t)(neg & 0x01),
            .reserved2 = 0,
            .spi_3w    = 0,
            .reserved3 = 0},
        1
    );
}