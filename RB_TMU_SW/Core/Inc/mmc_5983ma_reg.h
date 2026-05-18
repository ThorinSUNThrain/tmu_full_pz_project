/*
 * mmc_5983ma_reg.h
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */

#ifndef INC_MMC_5983MA_REG_H_
#define INC_MMC_5983MA_REG_H_
#include "main.h"
#include <stdbool.h>
 typedef struct {
    int32_t x;
    int32_t y;
    int32_t z;
} mmc5983_axes_raw_q31_t;

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} mmc5983_axes_raw_q15_t;

typedef struct {
    float x;
    float y;
    float z;
    float m3d;
} mmc5983_axes_real_f32_t;

typedef struct {
    mmc5983_axes_raw_q15_t  raw;
    mmc5983_axes_real_f32_t real;
} mmc5983_axes_16b_t;

typedef struct {
    mmc5983_axes_raw_q31_t  raw;
    mmc5983_axes_real_f32_t real;
} mmc5983_axes_18b_t;

/** @addtogroup  Interfaces_Functions */
typedef bool (*mmc5983_write_ptr)(void *, uint8_t, void *, size_t);
typedef bool (*mmc5983_read_ptr) (void *, uint8_t, void *, size_t);

// The MMC5983 I2C address
#define MMC5983_I2C_ADDRESS  0x60

// Chip ID from MMC5983 datasheet, stored in register 0x2F.
#define MMC5983_ID           0x30

#define MMC5983_18B_COUNTS_PER_G 16384.0f
#define MMC5983_16B_COUNTS_PER_G 4096.0f
#define GAUSS_TO_uT 100.0f

/* MMC5983 registers. */
typedef enum __attribute__((packed)) {
	MMC5983_XOUT_0     = 0x00,
	MMC5983_XOUT_1     = 0x01,
	MMC5983_YOUT_0     = 0x02,
	MMC5983_YOUT_1     = 0x03,
	MMC5983_ZOUT_0     = 0x04,
	MMC5983_ZOUT_1     = 0x05,
	MMC5983_XYZOUT_2   = 0x06,
	MMC5983_TOUT       = 0x07,
	MMC5983_STATUS     = 0x08,
	MMC5983_CONTROL_0  = 0x09,
	MMC5983_CONTROL_1  = 0x0A,
	MMC5983_CONTROL_2  = 0x0B,
	MMC5983_CONTROL_3  = 0x0C,
	MMC5983_PRODUCT_ID = 0x2F
} mmc5983_reg_t;

/* =============================================================================
 * The data registers bitfiled structure
 * ============================================================================= */
typedef struct __attribute__((packed)) {
	unsigned x_17_10:  8;
	unsigned x_9_2:    8;
	unsigned y_17_10:  8;
	unsigned y_9_2:    8;
	unsigned z_17_10:  8;
	unsigned z_9_2:    8;
	unsigned reserved: 2;
  unsigned z_1_0:    2;
  unsigned y_1_0:    2;
  unsigned x_1_0:    2;
} mmc5983_xyzout_t;

typedef struct __attribute__((packed)) {
	unsigned reserved: 2;
	unsigned z_1_0:    2;
	unsigned y_1_0:    2;
	unsigned x_1_0:    2;
} mmc5983_xyzout2_t;


/* =============================================================================
 * Device Status
 * ============================================================================= */
typedef struct __attribute__((packed)) {
    /* Indicates a measurement event of magnetic field is completed.
	 * This bit should be checked before reading the output.
	 * When the new measurement command is occurred, this bit turns to "0".
	 * When the measurement is finished, this bit will remain "1" till next measurement.
	 * Writing 1 into this bit will clear the corresponding interrupt.
	 */
    unsigned meas_m_done:   1;
	/* Indicates a measurement event of temperature is completed.
	 * When the new measurement command is occurred, this bit turns to "0".
	 * When the measurement is finished, this bit will remain "1" till next measurement.
	 * Writing 1 into this bit will clear the corresponding interrupt.
	 */
	unsigned meas_t_done:   1;
	/* Indicates the chip was able to successfully read its memory.
	 */
	unsigned reserved1:     2;
	unsigned otp_read_done: 1;
	unsigned reserved2:     3;
} mmc5983_status_t;

/* =============================================================================
 * Control Register 0
 * ============================================================================= */
typedef struct __attribute__((packed)) {
    /* Take magnetic field measurement, set ‘1’ will initiate measurement.
	 * This bit will be automatically reset to 0 at the end of each measurement.
	 * This bit and TM_T cannot be high at the same time.
	 */
    unsigned tm_m:             1;
	/* Take Temperature measurement, set ‘1’ will initiate measurement.
	 * This bit will be automatically reset to 0 at the end of each measurement.
	 * This bit and TM_M cannot be high at the same time.
	 */
	unsigned tm_t:             1;
	/* Writing "1" will enable the interrupt for completed measurements.
	 * Once a measurement is finished, either magnetic field or temperature,
	 * an interrupt will be sent to the host.
	 */
	unsigned int_meas_done_en: 1;
	/* Writing "1" will cause the chip to do the Set operation,
	 * which will allow large set current to flow through the sensor coils for 500ns.
	 * This bit is self-cleared at the end of Set operation.
	 */
	unsigned set:              1;
	/* Writing "1" will cause the chip to do the Reset operation,
	 * which will allow large reset current to flow through the sensor coils for 500ns.
	 * This bit is self-cleared at the end of Reset operation.
	 */
	unsigned reset:            1;
	/* Writing "1" will enable the feature of automatic set/reset.
	 */
	unsigned auto_sr_en:       1;
	/* Writing "1" will let the device to read the OTP data again.
	 * This bit will be automatically reset to 0 after the shadow registers
	 * for OTP are refreshed.
	 */
	unsigned otp_read:         1;
	unsigned reserved:         1;
} mmc5983_ctrl0_t;

/* =============================================================================
 * Control Register 1
 * ============================================================================= */
/* X/Y/Z channel measurements are taken in parallel.
* These bandwidth selection bits adjust the length of the decimation filter.
* They control the duration of each measurement.
*/
typedef enum __attribute__((packed)) {
	MMC5983_CTRL1_BW_8_0MS = 0b00,
	MMC5983_CTRL1_BW_4_0MS = 0b01,
	MMC5983_CTRL1_BW_2_0MS = 0b10,
	MMC5983_CTRL1_BW_0_5MS = 0b11
} mmc5983_ctrl1_bw_t;

typedef struct __attribute__((packed)) {
    unsigned bw:         2; // mmc5983_ctrl1_bw_t
	/* Writing "1" will disable X channel.
	 */
	unsigned x_inhibit:  1;
	/* Writing "1" will disable Y and Z channel.
	 */
	unsigned yz_inhibit: 2;
	unsigned reserved:   2;
	/* Writing "1" will cause the part to reset, similar to power-up.
	 * It will clear all registers and also reread OTP as part of its startup routine.
	 * The power on time is 10mS.
	 */
	unsigned sw_rst:     1;
} mmc5983_ctrl1_t;

/* =============================================================================
 * Control Register 2
 * ============================================================================= */
/* These bits determine how often the chip will take measurements in Continuous
 * Measurement Mode.
 * The frequency is based on the assumption that BW[1:0] = 00 (8mS).
 */
typedef enum __attribute__((packed)) {
	MMC5983_CTRL2_CM_FREQ_CONT_OFF = 0b000,
	MMC5983_CTRL2_CM_FREQ_1HZ      = 0b001,
	MMC5983_CTRL2_CM_FREQ_10HZ     = 0b010,
	MMC5983_CTRL2_CM_FREQ_20HZ     = 0b011,
	MMC5983_CTRL2_CM_FREQ_50HZ     = 0b100,
	MMC5983_CTRL2_CM_FREQ_100HZ    = 0b101,
	MMC5983_CTRL2_CM_FREQ_200HZ    = 0b110, // (BW=01) MMC5983_CTRL1_BW_2_0MS
	MMC5983_CTRL2_CM_FREQ_1000HZ   = 0b111  // (BW=11) MMC5983_CTRL1_BW_0_5MS
} mmc5983_ctrl2_cm_freq_t;

/* These bits determine how often the chip will do a set operation.
 * The device will perform a SET automatically per the setting in below table.
 */
typedef enum __attribute__((packed)){
    MMC5983_CTRL2_PRD_SET_1    = 0b000,
    MMC5983_CTRL2_PRD_SET_25   = 0b001,
    MMC5983_CTRL2_PRD_SET_75   = 0b010,
    MMC5983_CTRL2_PRD_SET_100  = 0b011,
    MMC5983_CTRL2_PRD_SET_250  = 0b100,
    MMC5983_CTRL2_PRD_SET_500  = 0b101,
    MMC5983_CTRL2_PRD_SET_1000 = 0b110,
    MMC5983_CTRL2_PRD_SET_2000 = 0b111,
} mmc5983_ctrl2_prd_set_t;

typedef struct __attribute__((packed)) {
    unsigned cm_freq:    3; // mmc5983_ctrl2_cm_freq_t
	/* Writing "1" will enable the continuous mode.
	 * In order to enter the continuous mode, CM_Freq[2:0] cannot be 000.
	 */
	unsigned cmm_en:     1;
	/* These bits determine how often the chip will do a set operation.
	 * The device will perform a SET automatically per the setting in below table.
	 */
	unsigned prd_set:    3; // mmc5983_ctrl2_prd_set_t
	/* Writing "1" will enable the feature of periodic set.
	 * This feature needs to work with both Auto_SR_en and Cmm_en bits set to 1.
	 */
	unsigned en_prd_set: 1;
} mmc5983_ctrl2_t;

/* =============================================================================
 * Control Register 2
 * ============================================================================= */
typedef struct __attribute__((packed)) {
    unsigned reserved1: 1;
	/* Writing "1" will apply an extra current flowing from the positive end
	 * to the negative end of an internal coil and result in an extra magnetic field.
	 * This feature can be used to check whether the sensor has been saturated.
	 */
	unsigned st_enp:    1;
	/* Writing "1" will apply an extra current flowing from the negative end
	 * to the positive end of an internal coil and result in an extra magnetic field.
	 * This feature can be used to check whether the sensor has been saturated.
	 */
	unsigned st_enm:    1;
	unsigned reserved2: 1;
	/* Writing a 1 into this location will put the device into 3-wire SPI mode.
	 */
	unsigned spi_3w:    1;
	unsigned reserved3: 1;
} mmc5983_ctrl3_t;

/* ================================================================
 *                       Functions prototypes
 * ================================================================ */
bool mmc5983_get_dev_id(uint8_t *pId);
void mmc5983_set_sensivity_factor(bool res_18b);
bool mmc5983_get_raw(void);
bool mmc5983_get_flt(void);
bool mmc5983_send_set(void);
bool mmc5983_send_reset(void);
bool mmc5983_start_measurement(void);
bool mmc5983_st_feature_toggle(const bool pos, const bool neg);


#endif /* INC_MMC_5983MA_REG_H_ */
