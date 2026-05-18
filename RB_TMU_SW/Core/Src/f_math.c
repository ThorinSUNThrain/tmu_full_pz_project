/*
 * f_math.c
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */


/*
* f_math.c
*
* Created:  06.09.2017
* Modified: 16.07.2023
* Modified: 05.01.2025
* Author:   Cron UA
*/
#include "main.h"
#include "f_math.h"
#include "float.h"
#include <assert.h>

/* ======================================================================
 * The function returns the modulus of a float
 * ======================================================================*/
float abs_f32(float x) {
    #ifdef HARDWARE_FPU
    float y;
    __ASM volatile(
        "VABS.F32 %0, %1 \n\t"
        : "=&t"(y)
        : "t"(x));
    return y;
    #else
    return (x >= 0) ? x : -x;
    #endif
}

/* ======================================================================
 * The function returns the modulus of a signed 32 bit value
 * ======================================================================*/
int32_t abs_q31(int32_t x) {
    return (x + (x >> 31)) ^ (x >> 31);
}

/* ======================================================================
 * The function returns the modulus of a signed 16 bit value
 * ======================================================================*/
int16_t abs_q15(int16_t x) {
    return (x + (x >> 15)) ^ (x >> 15);
}

/* ======================================================================
 * The function returns the modulus of the delta between two float values
 * ======================================================================*/
float abs_delta_f32(float minuend, float subtrahend) {
    float delta = minuend - subtrahend;
    #ifdef HARDWARE_FPU
    float abs_delta;
    __ASM volatile(
        "VABS.F32 %0, %1 \n\t"
        : "=&t"(abs_delta)
        : "t"(delta));
    return abs_delta;
    #else
    return (delta >= 0) ? delta : -delta;
    #endif
}

/* ======================================================================
 * The function returns the modulus of the delta between two signed values
 * ======================================================================*/
int32_t abs_delta_q31(int32_t minuend, int32_t subtrahend) {
    int32_t delta = minuend - subtrahend;
    return (delta + (delta >> 31)) ^ (delta >> 31);
}

/* ======================================================================
 * The function returns the modulus of the delta between two signed values
 * ======================================================================*/
int16_t abs_delta_q15(int16_t minuend, int16_t subtrahend) {
    int16_t delta = minuend - subtrahend;
    return (delta + (delta >> 15)) ^ (delta >> 15);
}

/* ======================================================================
 * The function extracts the square root of a float (integer method)
 * ======================================================================*/
float f_sqrt_i(float x)
{
    if (x < 0) return 0;
    int64_t mul   = 1000000000000;
    int32_t div   = 1000000;
    int64_t a_tmp = (int64_t)(x * mul);
    while ((a_tmp / div) < 0) {
        mul /= 100;
        div /= 10;
        a_tmp = (int64_t)(x * mul);
    }
    int64_t x_tmp  = (a_tmp / 0x3f00 + 0x3f00) >> 1;
    int64_t x_tmp_ = x_tmp;

    for (int i = 0; i < 100; i++) {
        x_tmp = (a_tmp / x_tmp + x_tmp) >> 1;
        if (x_tmp_ <= x_tmp) break;
        x_tmp_ = x_tmp;
    }
    return ((float)x_tmp) / div;
}

/* ======================================================================
 * The function scale up (x) to maintain precision and extracts the square root
 *
 * @param    x - number to extract the square root
 * @returns  square root of x
 * ======================================================================*/
int32_t sqrt_scaled_q31(int32_t x)
{
    if (x <= 0) return 0;
    int64_t a_tmp = (int64_t)x * INT_SCALE * INT_SCALE; // Scale up to maintain precision
    int64_t x_tmp = (a_tmp / 0x3f00 + 0x3f00) >> 1;
    int64_t x_tmp_ = x_tmp;

    for (int i = 0; i < 100; i++) {
        x_tmp = (a_tmp / x_tmp + x_tmp) >> 1;
        if (x_tmp_ <= x_tmp) break;
        x_tmp_ = x_tmp;
    }

    return (int32_t)x_tmp / INT_SCALE;
}

/* ======================================================================
 * The function extracts the square root of integer
 *
 * @param    x - number to extract the square root
 * @returns  square root of x
 * ======================================================================*/
int32_t sqrt_q31(int32_t x)
{
    if (x <= 0) return 0;
    #ifdef HARDWARE_FPU
    int32_t y;
    __asm volatile(
        "VCVT.F32.S32   %0, %1      \n\t"
        "VSQRT.F32      %1, %0      \n\t"
        "VCVT.S32.F32   %0, %1      \n\t"
        : "=&t"(y)
        : "t"(x)
    );
    return y;
    #else
    int64_t a_tmp = (int64_t)x;
    int64_t x_tmp = (a_tmp / 0x3f00 + 0x3f00) >> 1;
    int64_t x_tmp_ = x_tmp;
    for (int i = 0; i < 100; i++) {
        x_tmp = (a_tmp / x_tmp + x_tmp) >> 1;
        if (x_tmp_ <= x_tmp)  break;
        x_tmp_ = x_tmp;
    }
    return (int32_t)(x - (x_tmp * x_tmp) >= (x_tmp >> 1) ? x_tmp + 1 : x_tmp);
    #endif
}

/* ======================================================================
 * The function extracts the square root of integer
 *
 * @param    x - number to extract the square root
 * @returns  square root of x
 * ======================================================================*/
int16_t sqrt_q15(int16_t x) {
    if (x <= 0)
        return 0;
    #ifdef HARDWARE_FPU
    int32_t y;
    __asm volatile(
        "VCVT.F32.S32   %0, %1      \n\t"
        "VSQRT.F32      %1, %0      \n\t"
        "VCVT.S32.F32   %0, %1      \n\t"
        : "=&t"(y)
        : "t"(x)
    );
    return (int16_t)y;
    #else
    int32_t a_tmp = (int32_t)x;
    int32_t x_tmp = (a_tmp / 0x3f00 + 0x3f00) >> 1;
    int32_t x_tmp_ = x_tmp;
    for (int i = 0; i < 100; i++) {
        x_tmp = (a_tmp / x_tmp + x_tmp) >> 1;
        if (x_tmp_ <= x_tmp) break;
        x_tmp_ = x_tmp;
    }
    return (int16_t)(x - (x_tmp * x_tmp) >= (x_tmp >> 1) ? x_tmp + 1 : x_tmp);
    #endif
}

/* ======================================================================
 * The function extracts the square root of a float using Newton's method
 * * Don't use with number less than 1.0 to avoid low accuracy
 * ======================================================================*/
float sqrt_n_f32(float x)
{
    if (x <= 0) return 0;
    float delta = 0;
    float a = x;
    float y = 1.0f;

    while (x - y > F_MATH_ACCURACY && delta != x - y) {
        delta = x - y;
        x = (x + y) / 2.0f;
        y = a / x;
    }
    return x;
}

/* ======================================================================
 * The function extracts the square root of a float using fastest method
 * ======================================================================*/
float sqrt_f32(float x) {
    #ifdef HARDWARE_FPU
    float y;
    __ASM volatile(
        "VSQRT.F32 %0, %1 \n\t"
        : "=&t"(y)
        : "t"(x));
    return y;
    #else
    return (x < 1) ? sqrt_n_f32(x * 100) / 10 : sqrt_n_f32(x);
    #endif
}

/* ======================================================================
 * The function converts an angle in radian to degrees
 * ======================================================================*/
float rad2deg(float rad) {
    return ((180.0f / PI) * rad);
}

/* ======================================================================
 * The function converts an angle in degrees to radian
 * ======================================================================*/
float deg2rad(float deg) {
    return ((PI / 180.0f) * deg);
}

/* ======================================================================
 * The function normalize an angle in radian
 * ======================================================================*/
float normalize_rad(float rad) {
    while (rad >  PI) rad -= 2.0 * PI;
    while (rad < -PI) rad += 2.0 * PI;
    return rad;
}

/* ======================================================================
 * The function normalize an angle in degrees
 * ======================================================================*/
float normalize_deg(float deg) {
    while (deg >  180) deg -= 2.0 * 180;
    while (deg < -180) deg += 2.0 * 180;
    return deg;
}

/* ======================================================================
 * The function calculates the sine of a float
 * ======================================================================*/
float sin_f32(float rad)
{
    #ifdef HARDWARE_FPU
    float nrad;
    __ASM volatile(
        "VABS.F32 %0, %1 \n\t"
        : "=&t"(nrad)
        : "t"(rad)
    );
    if (nrad > PI) nrad = normalize_rad(rad);
    #else
    float nrad = normalize_rad(rad);
    #endif

    float sinVal = nrad;
    float term   = nrad;
    float cmp    = 1.0f;
    float squar  = nrad * nrad;

    const float lut[] = {
        -1.0f / (2 * 3),
        -1.0f / (4 * 5),
        -1.0f / (6 * 7),
        -1.0f / (8 * 9),
        -1.0f / (10 * 11),
        -1.0f / (12 * 13),
        -1.0f / (14 * 15),
        -1.0f / (16 * 17),
        -1.0f / (18 * 19),
        -1.0f / (20 * 21),
        -1.0f / (22 * 23),
        -1.0f / (24 * 25),
        -1.0f / (26 * 27),
        -1.0f / (28 * 29),
        -1.0f / (30 * 31),
        -1.0f / (32 * 33),
        -1.0f / (34 * 35),
        -1.0f / (36 * 37),
        -1.0f / (38 * 39)
    };

    for (int16_t i = 0; i < sizeof(lut) / sizeof(float); i++) {
        term   *= squar * lut[i];
        sinVal += term;
        #ifdef HARDWARE_FPU
        __ASM volatile(
            "VABS.F32 %0, %1 \n\t"
            : "=&t"(cmp)
            : "t"(term)
         );
        #else
        cmp = (term > 0) ? term : -term;
        #endif

        if (cmp < F_MATH_ACCURACY)
            break;
    }

    return sinVal;
}

/* ======================================================================
 * The function calculates the sine of a float
 * ======================================================================*/
float sin_deg_f32(float deg) {
    return sin_f32(deg2rad(deg));
}

/* ======================================================================
 * The function calculates the cosine from a float
 * ======================================================================*/
float cos_f32(float rad)
{
    #ifdef HARDWARE_FPU
    float nrad;
    __ASM volatile(
        "VABS.F32 %0, %1 \n\t"
        : "=&t"(nrad)
        : "t"(rad)
    );
    if (nrad > PI) nrad = normalize_rad(rad);
    #else
    float nrad = normalize_rad(rad);
    #endif

    float cosVal = 1.0f;
    float term   = 1.0f;
    float cmp    = 1.0f;
    float squar  = nrad * nrad;

    const float lut[] = {
        -1.0f / (1 * 2),
        -1.0f / (3 * 4),
        -1.0f / (5 * 6),
        -1.0f / (7 * 8),
        -1.0f / (9 * 10),
        -1.0f / (11 * 12),
        -1.0f / (13 * 14),
        -1.0f / (15 * 16),
        -1.0f / (17 * 18),
        -1.0f / (19 * 20),
        -1.0f / (21 * 22),
        -1.0f / (23 * 24),
        -1.0f / (25 * 26),
        -1.0f / (27 * 28),
        -1.0f / (29 * 30),
        -1.0f / (31 * 32),
        -1.0f / (33 * 34),
        -1.0f / (35 * 36),
        -1.0f / (37 * 38),
        -1.0f / (39 * 40)
    };

    for (int16_t i = 0; i < sizeof(lut) / sizeof(float); i++) {
        term   *= squar * lut[i];
        cosVal += term;
        #ifdef HARDWARE_FPU
        __ASM volatile(
            "VABS.F32 %0, %1 \n\t"
            : "=&t"(cmp)
            : "t"(term)
         );
        #else
        cmp = (term > 0) ? term : -term;
        #endif

        if (cmp < F_MATH_ACCURACY)
            break;
    }

    return cosVal;
}

/* ======================================================================
 * The function calculates the cosine from a float
 * ======================================================================*/
float cos_deg_f32(float deg) {
    return cos_f32(deg2rad(deg));
}

/* ======================================================================
 * Normalize the angle to the range [0, 2π) in scaled integer representation
 * ======================================================================*/
int32_t normalize_rad_scaled(int32_t rad_scaled)
{
    const int32_t two_pi = 2 * PI_SCALED;
    rad_scaled = rad_scaled % two_pi;
    if (rad_scaled < 0) {
        rad_scaled += two_pi;
    }
    return rad_scaled;
}

/* ======================================================================
 * The function calculates the sine from a scaled integer angle in radians
 * ======================================================================*/
int32_t sin_scaled_q31(int32_t rad_scaled)
{
    int32_t nrad    = normalize_rad_scaled(rad_scaled);
    int32_t sin_val = nrad;
    int32_t term    = nrad;
    int64_t squar   = (int64_t)nrad * nrad / ANGLE_SCALE;

    // Calculate sine using the Taylor series expansion
    for (int32_t i = 3; (term > F_MATH_ACCURACY_SCALED) || (term < -F_MATH_ACCURACY_SCALED); i += 2) {
        term = (int64_t)(-term) * squar / ((i - 1) * i) / ANGLE_SCALE;
        sin_val += term;
    }

    return sin_val;
}

/* ======================================================================
 * The function calculates the sine of an angle in degrees (scaled)
 * ======================================================================*/
int32_t sin_deg_scaled_q31(int32_t deg_scaled) {
    // Convert degrees to radians (using scaling)
    int32_t rad = (int64_t)deg_scaled * PI_SCALED / (180 * ANGLE_SCALE);
    return sin_scaled_q31(rad);
}

/* ======================================================================
 * The function calculates the cosine from a scaled integer angle in radians
 * ======================================================================*/
int32_t cos_scaled_q31(int32_t rad_scaled)
{
    int32_t nrad    = normalize_rad_scaled(rad_scaled);
    int32_t cos_val = ANGLE_SCALE;
    int32_t term    = ANGLE_SCALE;
    int64_t squar   = (int64_t)nrad * nrad / ANGLE_SCALE;

    // Calculate cosine using the Taylor series expansion
    for (int32_t i = 2; (term > F_MATH_ACCURACY_SCALED) || (term < -F_MATH_ACCURACY_SCALED); i += 2) {
        term = (int64_t)(-term) * squar / ((i - 1) * i) / ANGLE_SCALE;
        cos_val += term;
    }

    return cos_val;
}

/* ======================================================================
 * The function calculates the cosine of an angle in degrees (scaled)
 * ======================================================================*/
int32_t cos_deg_scaled_q31(int32_t deg_scaled) {
    // Convert degrees to radians (using scaling)
    int32_t rad = (int64_t)deg_scaled * PI_SCALED / (180 * ANGLE_SCALE);
    return cos_scaled_q31(rad);
}

/* ======================================================================
 * The function calculates the tangent from a float
 * ======================================================================*/
float tan_f32(float rad)
{
    float sinVal = sin_f32(rad);
    float cosVal = cos_f32(rad);

    // check for division by zero
    if (cosVal == 0.0f) {
        // error handling, cosVal should never be 0
        return 0.0f; // or some error value
    }

    return sinVal / cosVal;
}

/* ======================================================================
 * The function calculates the tangent from a float
 * ======================================================================*/
float tan_deg_f32(float deg) {
    return tan_f32(deg2rad(deg));
}

/* ======================================================================
 * The function calculates the cotangent from a float
 * ======================================================================*/
float ctan_f32(float rad) {
    float sinVal = sin_f32(rad);
    float cosVal = cos_f32(rad);

    // check for division by zero
    if (sinVal == 0.0f) {
        // error handling, sinVal should never be 0
        return 0.0f; // or some error value
    }

    return cosVal / sinVal;
}

/* ======================================================================
 * The function calculates the cotangent from a float
 * ======================================================================*/
float ctan_deg_f32(float deg) {
    return ctan_f32(deg2rad(deg));
}

/* ======================================================================
 * The function calculates the arcsine from a float
 * ======================================================================*/
float asin_f32(float x) {
    if (x < -1.0f || x > 1.0f)
        return 0;  // out of range

    if (x > 0.5f)  return  HALF_PI - 2 * asin_f32(sqrt_f32((1.0f - x) / 2.0f));
    if (x < -0.5f) return -HALF_PI - 2 * asin_f32(sqrt_f32((1.0f + x) / 2.0f));

    // Coefficients for the Maclaurin series of arcsin(x)
    float coeffs[] = {1.0f, 1.0f / 6.0f, 3.0f / 40.0f, 5.0f / 112.0f, 35.0f / 1152.0f};
    int num_coeffs = sizeof(coeffs) / sizeof(coeffs[0]);

    float x_squar = x * x;
    float x_pow   = x;
    float rad     = 0.0f;

    for (int i = 0; i < num_coeffs; i++) {
        rad   += coeffs[i] * x_pow;
        x_pow *= x_squar;
    }

    return rad;
}

/* ======================================================================
 * The function calculates the arcsine from a Q15
 * Input : x in Q15 ([-1,1))
 * Output: asin(x) in radians scaled to Q15 (π/2 ≈ 16384)
 * ======================================================================*/
int16_t asin_q15(int16_t x) {
    const int16_t Q15_ONE = 32767;
    const int16_t Q15_HALF = 16384;
    const int16_t HALF_PI_SCALED_Q15 = 16384;

    if (x > Q15_ONE || x < -Q15_ONE)
        return 0;
    if (x == -32768)
        return -HALF_PI_SCALED_Q15;
    if (x < 0)
        return -asin_q15(-x);

    if (x > Q15_HALF) {
        int32_t arg_val = (32768L - (int32_t)x) >> 1;
        int32_t arg_q30 = arg_val << 15;
        int16_t sqrt_res = (int16_t)sqrt_q31(arg_q30);

        int16_t asin_res = asin_q15(sqrt_res);
        return HALF_PI_SCALED_Q15 - (asin_res << 1);
    }

    // coeff_q15 = (coeff_float / π) * 2^15
    const int32_t coeffs[] = {
        10430, // (1.0f / M_PI)
        1738,  // (1.0f / 6.0f / M_PI)
        782,   // (3.0f / 40.0f / M_PI)
        466,   // (5.0f / 112.0f / M_PI)
        317    // (35.0f / 1152.0f / M_PI)
    };
    int16_t x_squar = (int16_t)(((int32_t)x * x) >> 15);
    int16_t x_pow = x;
    int32_t rad32 = 0;

    for (int i = 0; i < (sizeof(coeffs) / sizeof(coeffs[0])); i++) {
        rad32 += (int32_t)coeffs[i] * x_pow;
        x_pow = (int16_t)(((int32_t)x_pow * x_squar) >> 15);
    }

    return (int16_t)(rad32 >> 15);
}

/* ======================================================================
 * The function calculates the arcsine from a Q31
 * Input : x in Q31 ([-1,1))
 * Output: asin(x) in radians scaled to Q31 (π/2 ≈ 1073741824)
 * ======================================================================*/
int32_t asin_q31(int32_t x) {
    const int32_t Q31_ONE  = 2147483647;
    const int32_t Q31_HALF = 1073741824;
    const int32_t HALF_PI_SCALED_Q31 = 1073741824;

    if (x > Q31_ONE || x < -Q31_ONE)
        return 0;
    if (x == (int32_t)0x80000000)
        return -HALF_PI_SCALED_Q31;

    if (x < 0) {
        return -asin_q31(-x);
    }

    if (x > Q31_HALF) {
        int32_t arg_val_q31 = (int32_t)((2147483648LL - (int64_t)x) >> 1);
        int16_t arg_q15 = (int16_t)(arg_val_q31 >> 16);
        int32_t arg_q30 = (int32_t)arg_q15 << 15;
        int16_t sqrt_res_q15 = (int16_t)sqrt_q31(arg_q30);
        int32_t sqrt_res_q31 = (int32_t)sqrt_res_q15 << 16;
        int32_t asin_res = asin_q31(sqrt_res_q31);
        return HALF_PI_SCALED_Q31 - (asin_res << 1);
    }

    // coeff_q31 = (coeff_float / π) * 2^31
    const int32_t coeffs[] = {
        683565275, // (1.0f / M_PI)
        113927546, // (1.0f / 6.0f / M_PI)
        51267395,  // (3.0f / 40.0f / M_PI)
        30532885,  // (5.0f / 112.0f / M_PI)
        20794931   // (35.0f / 1152.0f / M_PI)
    };

    int32_t x_squar = (int32_t)(((int64_t)x * x) >> 31);
    int32_t x_pow = x;
    int64_t rad64 = 0;

    for (int i = 0; i < (sizeof(coeffs) / sizeof(coeffs[0])); i++) {
        rad64 += (int64_t)coeffs[i] * x_pow;
        x_pow = (int32_t)(((int64_t)x_pow * x_squar) >> 31);
    }
    return (int32_t)(rad64 >> 31);
}

/* ======================================================================
 * The function calculates the arcsine from a float
 * ======================================================================*/
float asin_deg_f32(float x) {
    return rad2deg(asin_f32(x));
}

/* ======================================================================
 * The function calculates the arc cosine from a float
 * ======================================================================*/
float acos_f32(float x) {
    return HALF_PI - asin_f32(x);
}

/* ======================================================================
 * The function calculates the arc cosine from a Q15
 * Input : x in Q15 ([-1,1))
 * Output: acos(x) in radians scaled to Q15 (π/2 ≈ 16384)
 * ======================================================================*/
int16_t acos_q15(int16_t x) {
    const int16_t HALF_PI_SCALED_Q15 = 16384;
    return HALF_PI_SCALED_Q15 - asin_q15(x);
}

/* ======================================================================
 * The function calculates the arc cosine from a Q31
 * Input : x in Q31 ([-1,1))
 * Output: acos(x) in radians scaled to Q31 (π/2 ≈ 1073741824)
 * ======================================================================*/
int32_t acos_q31(int32_t x) {
    const int32_t HALF_PI_SCALED_Q31 = 1073741824;
    return HALF_PI_SCALED_Q31 - asin_q31(x);
}

/* ======================================================================
 * The function calculates the arc cosine from a float
 * ======================================================================*/
float acos_deg_f32(float x) {
    return rad2deg(acos_f32(x));
}

/* ======================================================================
 * The function calculates the arctangent from a float
 * ======================================================================*/
float atan_f32(float x)
{
    const float ONEQTR_PI = PI / 4.0;
    float r, angle;
    float abs_val = abs_f32(x) + F_MATH_ACCURACY;

    r = (1 - abs_val) / (1 + abs_val);
    angle = ONEQTR_PI + (0.1963f * r * r - 0.9817f) * r;
    return (x < 0.0f) ? -angle : angle;
}

/* ======================================================================
 * The function calculates the arctangent from a Q15
 * Input : x in Q15 ([-32767,32767))
 * Output: atan(x) in radians scaled to Q15 (π/2 ≈ 16384)
 * ======================================================================*/
int16_t atan_q15(int16_t x) {
    // Handle edge case for minimum int15_t value
    if (x == (int16_t)(0x8000)) x = 0x7fff;
    // abs_val = abs(x)
    int16_t abs_val = abs_q15(x);
    // Coefficients for polynomial approximation
    const int16_t ONEQTR_PI_SCALED = 8192;
    const int16_t C1_SCALED = 2047;
    const int16_t C2_SCALED = -10240;
    // r = (1 - abs_val) / (1 + abs_val)
    int32_t num_32 = (int32_t)0x7fff - abs_val;
    int32_t den_32 = (int32_t)0x7fff + abs_val;
    if (den_32 == 0)
        return (x < 0) ? -ONEQTR_PI_SCALED : ONEQTR_PI_SCALED;
    // angle = ONEQTR_PI + (c1 * r^2 + c2) * r
    int16_t r = (int16_t)(((int64_t)num_32 << 15) / den_32);
    int16_t r_sq  = (int16_t)(((int32_t)r * r) >> 15);
    int16_t term1 = (int16_t)(((int32_t)C1_SCALED * r_sq) >> 15);
    int16_t term2 = term1 + C2_SCALED;
    int16_t poly  = (int16_t)(((int32_t)term2 * r) >> 15);
    int16_t angle = ONEQTR_PI_SCALED + poly;
    // return angle with the correct sign
    return (x < 0) ? -angle : angle;
}

/* ======================================================================
 * The function calculates the arctangent from a Q31
 * Input : x in Q31 ([-2147483647, 2147483647])
 * Output: atan(x) in radians scaled to Q31 (π/2 ≈ 1073741824)
 * ======================================================================*/
int32_t atan_q31(int32_t x) {
    // Handle edge case for minimum int32_t value
    if (x == (int32_t)(0x80000000)) x = 0x7fffffff;
    // abs_val = abs(x)
    int32_t abs_val = abs_q31(x);
    // Coefficients for polynomial approximation
    const int32_t ONEQTR_PI_SCALED = 536870912; // 0.25 * 2^31
    const int32_t C1_SCALED = 134160442;        // (0.1963 / PI) * 2^31
    const int32_t C2_SCALED = -671088640;       // (-0.9817 / PI) * 2^31
    // r = (1 - abs_val) / (1 + abs_val)
    int64_t num_64 = (int64_t)0X7fffffff - abs_val;
    int64_t den_64 = (int64_t)0X7fffffff + abs_val;
    if (den_64 == 0)
        return (x < 0) ? -ONEQTR_PI_SCALED : ONEQTR_PI_SCALED;
    int32_t r = (int32_t)((num_64 << 31) / den_64);
    // angle = ONEQTR_PI + (c1 * r^2 + c2) * r
    int32_t r_sq  = (int32_t)(((int64_t)r * r) >> 31);
    int32_t term1 = (int32_t)(((int64_t)C1_SCALED * r_sq) >> 31);
    int32_t term2 = term1 + C2_SCALED;
    int32_t poly  = (int32_t)(((int64_t)term2 * r) >> 31);
    int32_t angle = ONEQTR_PI_SCALED + poly;
    // return angle with the correct sign
    return (x < 0) ? -angle : angle;
}

/* ======================================================================
 * The function calculates the arctangent y/x from a float
 * ======================================================================*/
float atan2_f32(float y, float x)
{
    const float ONEQTR_PI = PI / 4.0;
    const float THRQTR_PI = 3.0 * PI / 4.0;
    float r, angle;
    float abs_y = abs_f32(y) + F_MATH_ACCURACY;
    if ( x < 0.0f ) {
        r = (x + abs_y) / (abs_y - x);
        angle = THRQTR_PI;
    } else {
        r = (x - abs_y) / (x + abs_y);
        angle = ONEQTR_PI;
    }
    angle += (0.1963f * r * r - 0.9817f) * r;
    return (y < 0.0f) ? -angle : angle;
}

/* ======================================================================
 * The function calculates the arctangent y/x from a Q15
 * Input : y,x in Q15 ([-32767,32767])
 * Output: atan2(y,x) in radians scaled to Q15 (π/2 ≈ 16384)
 * ======================================================================*/
int16_t atan2_q15(int16_t y, int16_t x) {
    /* guard the most negative */
    if (x == (int16_t)0x8000) x = 0x7fff;
    if (y == (int16_t)0x8000) y = 0x7fff;
    const int16_t ONEQTR_PI_SCALED = 8192;   /* π/4 */
    const int16_t THRQTR_PI_SCALED = 24576;  /* 3π/4 */
    const int16_t C1_SCALED = 2047;          /* (0.1963/π)*2^15 */
    const int16_t C2_SCALED = -10240;        /* (-0.9817/π)*2^15 */
    int16_t abs_y = abs_q15(y);
    if (abs_y == 0) abs_y = 1;
    int16_t r, base;
    if (x < 0) {
        /* r = (x + |y|) / (|y| - x) → Q15 */
        int32_t num = (int32_t)x + (int32_t)abs_y;
        int32_t den = (int32_t)abs_y - (int32_t)x;
        if (den == 0) den = (den < 0) ? -1 : 1;
        r = (int16_t)(( (int64_t)num << 15 ) / den);
        base = THRQTR_PI_SCALED;
    } else {
        /* r = (x - |y|) / (x + |y|) */
        int32_t num = (int32_t)x - (int32_t)abs_y;
        int32_t den = (int32_t)x + (int32_t)abs_y;
        if (den == 0) den = (den < 0) ? -1 : 1;
        r = (int16_t)(( (int64_t)num << 15 ) / den);
        base = ONEQTR_PI_SCALED;
    }
    /* angle = base + (C1*r^2 + C2)*r → Q15 */
    int32_t r2    = ( (int32_t)r * r ) >> 15;
    int32_t term1 = ( (int32_t)C1_SCALED * r2 ) >> 15;
    int32_t term2 = term1 + C2_SCALED;
    int32_t poly  = ( term2 * (int32_t)r ) >> 15;
    int32_t angle = (int32_t)base + poly;
    if (y < 0) angle = -angle;
    if (angle >  32767) angle =  32767;
    if (angle < -32768) angle = -32768;
    return (int16_t)angle;
}

/* ======================================================================
 * The function calculates the arctangent y/x from a Q31
 * Input : y,x in Q31 ([-2147483647, 2147483647])
 * Output: atan2(y,x) in radians scaled to Q31 (π/2 ≈ 1073741824)
 * ======================================================================*/
int32_t atan2_q31(int32_t y, int32_t x) {
    if (x == (int32_t)0x80000000) x = 0x7fffffff;
    if (y == (int32_t)0x80000000) y = 0x7fffffff;
    const int32_t ONEQTR_PI_SCALED =  536870912;  /* π/4  = 0.25 * 2^31 */
    const int32_t THRQTR_PI_SCALED = 1610612736;  /* 3π/4 = 0.75 * 2^31 */
    const int32_t C1_SCALED = 134160442;          /* (0.1963/π)*2^31 */
    const int32_t C2_SCALED = -671088640;         /* (-0.9817/π)*2^31 */
    int32_t abs_y = abs_q31(y);
    if (abs_y == 0) abs_y = 1;
    int32_t r, base;
    if (x < 0) {
        /* r = (x + |y|) / (|y| - x)  → Q31 */
        int64_t num = (int64_t)x + (int64_t)abs_y;
        int64_t den = (int64_t)abs_y - (int64_t)x;
        if (den == 0) den = (den < 0) ? -1 : 1;
        r = (int32_t)(( num << 31 ) / den);
        base = THRQTR_PI_SCALED;
    } else {
        /* r = (x - |y|) / (x + |y|) */
        int64_t num = (int64_t)x - (int64_t)abs_y;
        int64_t den = (int64_t)x + (int64_t)abs_y;
        if (den == 0) den = (den < 0) ? -1 : 1;
        r = (int32_t)(( num << 31 ) / den);
        base = ONEQTR_PI_SCALED;
    }
    /* angle = base + (C1*r^2 + C2)*r  (Q31) */
    int64_t r2    = ( (int64_t)r * r ) >> 31;
    int64_t term1 = ( (int64_t)C1_SCALED * r2 ) >> 31;
    int64_t term2 = term1 + C2_SCALED;
    int64_t poly  = ( term2 * (int64_t)r ) >> 31;
    int64_t angle = (int64_t)base + poly;
    if (y < 0) angle = -angle;
    if (angle >  2147483647LL) angle =  2147483647LL;
    if (angle < -2147483648LL) angle = -2147483648LL;
    return (int32_t)angle;
}

/* ======================================================================
 * The function rounds the input float value to the nearest integer
 * ======================================================================*/
float roundf_f32(float x) {
  return (x - (int64_t)x >= 0.5f) ? (int64_t)(x + 1) : (int64_t)x;
}

/* ======================================================================
 * The function calculates the exponent power
 * ======================================================================*/
float exp_f32(float x)
{
    float sum   = 1.0f;
    float term  = 1.0f;
    float delta = 0.0f;

    for (uint8_t i = 1; i < 100; i++) {
        float last_sum = sum;
        term *= x / i;
        sum  += term;
        delta = sum - last_sum;
        if (delta < F_MATH_ACCURACY && delta > -F_MATH_ACCURACY)
            break;
    }
    return sum;
}

/* ======================================================================
 * The function calculates the natural logarithm
 * ======================================================================*/
float ln_f32(float x)
{
    int radix = 0;
    if (x == 0.0f) {
        return FLT_MAX;
    } else if (x < 0.1f) {
        while(x < 0.1f) {
            radix--;
            x *= 10.0f;
        }
    } else if (x > 10.0f){
        while (x > 10.0f) {
            radix++;
            x /= 10.0f;
        }
    }
    float r  = (x - 3.1622776f) / (x + 3.1622776f);
    float r2 = r * r;
    float mantissa = 0.21139497f * r2;
    mantissa += 0.15361371f;
    mantissa *= r2;
    mantissa += 0.29115068f;
    mantissa *= r2;
    mantissa += 0.86855434f;
    mantissa *= r;
    mantissa += 0.5f;
    return ((radix + mantissa) / 0.43429448190f);
}

/* ======================================================================
 * The function calculates the natural logarithm v.2
 * ======================================================================*/
float ln_2_f32(float x)
{
    float sum   = 0;
    float power = (x - 1) / x;
    float term  = power;
    float delta;
    for (uint8_t i = 2, j = 1; i <= 100; i++, j++) {
        float last_sum = sum;
        sum  += term;
        term *= power * j / i;
        delta = sum - last_sum;
        if (delta < F_MATH_ACCURACY && delta > -F_MATH_ACCURACY)
            break;
    }
    return sum;
}

/* ======================================================================
 * The function calculates the natural logarithm of (1 + x)
 * ======================================================================*/
float log1p_f32(float x)
{
    float sum = 0;
    float power = x / (1 + x);
    float term = power;
    float delta;
    for (uint8_t i = 2, j = 1; i <= 100; i++, j++) {
        float last_sum = sum;
        sum += term;
        term *= power * j / i;
        delta = sum - last_sum;
        if (delta < F_MATH_ACCURACY && delta > -F_MATH_ACCURACY)
            break;
    }
    return sum;
}

/* ======================================================================
 * The function calculates the logarithm of x number to an arbitrary base
 * ======================================================================*/
float log_f32(float base, float x) {
    return ln_f32(x) / ln_f32(base);
}

/* ======================================================================
 * The function calculates the decimal logarithm of x number
 * ======================================================================*/
float log10_f32(float x) {
    return ln_f32(x) / 2.302585092994f;
}

/* ======================================================================
 * The function raises the number x to the power of y
 * ======================================================================*/
float pow_f32(float x, float y)
{
    if (y == 0) return 1;
    int64_t ix  = (int64_t)x;
    int64_t ix_ = (int64_t)x;
    float   x_  = x;
    int64_t iy  = (int64_t)y * ((y > 0) ? 1 : -1);

    // Power is an integer so just multiply the value in a cycle
    if (y == iy && y < 50) {
        // Value is an integer so simplify math using 64 bit integer
        if (x == ix) {
            for (uint32_t i = 0; i < iy; i++) ix *= ix_;
            x = (float)ix;
        } else {
            for (uint32_t i = 0; i < iy; i++) x *= x_;
        }
    // If the power is fractional, use exponentiation method
    } else {
       return exp_f32(y * ln_f32(x));
    }

    return (y < 0) ? 1.0 / x : x;
}

/* ======================================================================
 * The function return power of 2
 * ======================================================================*/
int32_t pow2_q15(int16_t x) {
    return ((int32_t)x) * ((int32_t)x);
}

/* ======================================================================
 * The function return power of 2
 * ======================================================================*/
int64_t pow2_q31(int32_t x) {
    return ((int64_t)x) * ((int64_t)x);
}

/* ======================================================================
 * The function extracts the root of the number x to the power of y
 * ======================================================================*/
float root_f32(float x, float y) {
    return exp_f32((1.0f / y) * ln_f32(x));
}

/* ======================================================================
 * The function return factorial of the number (maximum value is 20!)
 * ======================================================================*/
uint64_t factorial(uint8_t x)
{
    if (!x || x > 20) return 0;
    uint64_t fact = 1;
    for (uint8_t n = 1; n < x + 1; n++) fact *= n;
    return fact;
}

/* ======================================================================
 * The function return inv factorial of the number (maximum value is 20!)
 * ======================================================================*/
float invfactorial_f32(uint8_t x)
{
    if (!x || x > 20) return 0;
    return (1.0f / factorial(x));
}

/* ======================================================================
 *                          LPF Digital Filter
 * ======================================================================*/
/* ======================================================================
 * LPF (Low Pass Filter) with floating point arithmetic.
 * Formula: Y(n) = (1-B)*Y(n-1) + B*X(n) = Y(n-1) - B*(Y(n-1)-X(n))
 *
 * beta (B) has to be 0 < beta < 1
 * recommended beta = 0.025
 * ======================================================================*/
void lpf_filter_f32 (float beta, float inp, float *out)
{
    *out -= ((*out - inp) * beta);
}

/* ======================================================================
 * LPF (Low Pass Filter) with Q31 fixed-point arithmetic.
 * Formula: Y(n) = Y(n-1) + B*(X(n)-Y(n-1))
 *
 * inp, out: Q31 fixed-point values (int32_t)
 * beta:     The filter coefficient B in Q31 format.
 *           has to be 0 < (beta*2^15) < (1*2^15)
 *           example: beta = 0.1 * (1 << 15)
 * ======================================================================*/
void lpf_filter_q31 (int32_t beta, int32_t inp, int32_t *out)
{
    int64_t diff = (int64_t)inp - (int64_t)(*out); /* Q31 */
    int64_t prod = diff * (int64_t)beta;           /* Q31*Q15 = Q46 */

    /* round to nearest and back to Q31 */
    prod += (prod >= 0) ? (1LL << 14) : -(1LL << 14);
    *out += (int32_t)(prod >> 15); /* Q31 */
}

/* ======================================================================
 * LPF (Low Pass Filter) with Q15 fixed-point arithmetic.
 * Formula: Y(n) = Y(n-1) + B*(X(n)-Y(n-1))
 *
 * inp, out: Q15 fixed-point values (int16_t)
 * beta:     The filter coefficient B in Q15 format.
 *           has to be 0 < (beta*2^7) < (1*2^7)
 *           example: beta = 0.1 * (1 << 7)
 * ======================================================================*/
void lpf_filter_q15 (int16_t beta, int16_t inp, int16_t *out)
{
    int32_t diff = (int32_t)inp - (int32_t)(*out); /* Q15 */
    int32_t prod = diff * (int32_t)beta;           /* Q15*Q7 = Q22 */

    /* round to nearest and back to Q15 */
    prod += (prod >= 0) ? (1 << 6) : -(1 << 6);
    *out += (int16_t)(prod >> 7); /* Q15 */
}

/* ======================================================================
 *                         DIGITAL HIGH-PASS FILTER (HPF)
 * ======================================================================*/

/* ======================================================================
 * HPF (High-Pass Filter) with floating-point arithmetic.
 * Formula: Y(n) = α * ( Y(n-1) + X(n) - X(n-1) )
 *
 * alpha has to be 0 < alpha < 1
 * recommended alpha = 0.95f
 * ======================================================================*/
void hpf_filter_f32(float alpha, float inp, float prev_inp, float *out)
{
    *out = alpha * (*out + inp - prev_inp);
}

/* ======================================================================
 * HPF (High-Pass Filter) with Q31 fixed-point arithmetic.
 * Formula: Y(n) = α * ( Y(n-1) + X(n) - X(n-1) )
 *
 * inp, prev_inp, out: Q31 fixed-point values (int32_t)
 * alpha:               The filter coefficient α in Q15 format (int32_t).
 *                      Must satisfy 0 < alpha < 1 (in Q15).
 *                      example: alpha = (int32_t)(0.95f * (1 << 15));
 *
 * Internals:
 *   (Q31 + Q31 - Q31) = Q31
 *   Q31 * Q15 = Q46  → round-to-nearest → Q31
 * ======================================================================*/
void hpf_filter_q31(int32_t alpha, int32_t inp, int32_t prev_inp, int32_t *out)
{
    int64_t acc  = (int64_t)(*out) + (int64_t)inp - (int64_t)prev_inp; /* Q31 */
    int64_t prod = acc * (int64_t)alpha;                               /* Q46 */

    /* round to nearest and back to Q31 */
    prod += (prod >= 0) ? (1LL << 14) : -(1LL << 14);
    *out = (int32_t)(prod >> 15);                                       /* Q31 */
}

/* ======================================================================
 * HPF (High-Pass Filter) with Q15 fixed-point arithmetic.
 * Formula: Y(n) = α * ( Y(n-1) + X(n) - X(n-1) )
 *
 * inp, prev_inp, out: Q15 fixed-point values (int16_t)
 * alpha:               The filter coefficient α in Q7 format (int16_t).
 *                      Must satisfy 0 < alpha < 1 (in Q7).
 *                      example: alpha = (int16_t)(0.95f * (1 << 7));
 *
 * Internals:
 *   (Q15 + Q15 - Q15) = Q15
 *   Q15 * Q7 = Q22    → round-to-nearest → Q15
 * ======================================================================*/
void hpf_filter_q15(int16_t alpha, int16_t inp, int16_t prev_inp, int16_t *out)
{
    int32_t acc  = (int32_t)(*out) + (int32_t)inp - (int32_t)prev_inp; /* Q15 */
    int32_t prod = acc * (int32_t)alpha;                               /* Q22 */

    /* round to nearest and back to Q15 */
    prod += (prod >= 0) ? (1 << 6) : -(1 << 6);
    *out = (int16_t)(prod >> 7);                                       /* Q15 */
}


/* ======================================================================
 *                    Complementary HPF Digital Filter
 * ======================================================================*/
/*
 * ======================================================================
 * HPF (High Pass Filter) with floating-point arithmetic
 * Filter equation:
 * Y'(n) = Y'(n-1) - (B*(Y'(n-1)-X(n)))
 * Y(n)  = X(n) - Y'(n)
 *
 * beta has to be 0 < beta < 1
 * recommended beta = 0.02
 * ======================================================================
 */
void compl_hpf_filter_f32(float inp, float *out, compl_hpf_f32_t *f) {
    f->lpf -= (f->lpf - inp) * f->beta;
    *out = inp - f->lpf;
}

/*
 * ======================================================================
 * HPF (High Pass Filter) with fixed arithmetic Q31
 * Filter equation:
 * Y'(n) = Y'(n-1) - (B*(Y'(n-1)-X(n)))
 * Y(n)  = X(n) - Y'(n)
 *
 * beta   has to be 0 < (beta*2^15) < (1*2^15)
 * recommended beta = 0.02 * (1 << 15)
 * ======================================================================
 */
void compl_hpf_filter_q31(int32_t inp, int32_t *out, compl_hpf_q31_t *f) {
    int64_t tmp = ((int64_t)inp) << 16;
    f->lpf -= ((f->lpf - tmp) * f->beta) >> 15;
    *out = (int32_t)((tmp - f->lpf) >> 16);
}

/*
 * ======================================================================
 * HPF (High Pass Filter) with fixed arithmetic Q15
 * Filter equation:
 * Y'(n) = Y'(n-1) - (B*(Y'(n-1)-X(n)))
 * Y(n)  = X(n) - Y'(n)
 *
 * beta   has to be 0 < (beta*2^7) < (1*2^7)
 * recommended beta = 0.02 * (1 << 7)
 * ======================================================================
 */
void compl_hpf_filter_q15(int16_t inp, int16_t *out, compl_hpf_q15_t *f) {
    int32_t tmp = ((int32_t)inp) << 8;
    f->lpf -= ((f->lpf - tmp) * f->beta) >> 7;
    *out = (int16_t)((tmp - f->lpf) >> 8);
}

/* ======================================================================
 *            Gated Complementary HPF Digital Filter with window
 * ======================================================================*/
/**
 * @brief  Gated Complementary high-pass filter with window
 * @param  inp   New input sample.
 * @param  out   Pointer to output (high-passed value = inp – mean).
 * @param  f     Pointer to filter state structure.
 *
 * This filter maintains a running estimate of the local DC level (mean)
 * but only updates it when the signal`s dynamic range over the window
 * is small (below thr).  That way, large transients pass through
 * unaffected, while slow drifts get removed.
 */
void win_compl_hpf_filter_f32(float inp, float *out, win_compl_hpf_f32_t *f)
{
    /* On first sample of a new window, reset min/max and accumulator */
    if (f->smps == 0) {
        f->max = inp;
        f->min = inp;
        f->accum = 0.0f;
    }

    /* Track min and max over the window */
    if (inp > f->max) f->max = inp;
    if (inp < f->min) f->min = inp;

    /* Accumulate sum for potential baseline update */
    f->accum += inp;
    f->smps++;

    /* Once we've collected 'window' samples, decide whether to update baseline */
    if (f->smps >= f->win) {
        float span = f->max - f->min;
        if (span < f->thr) {
            /* Window is 'stable' (no large swings) -> update baseline */
            float avg = f->accum / (float)f->win;
            /* Smoothly incorporate new average: mean <- (mean + avg) / 2 */
            f->mean = 0.5f * (f->mean + avg);
        }
        /* Reset for the next window */
        f->smps = 0;
        /* next call will zero accum/min/max automatically */
    }

    /* High-pass output = input minus current DC estimate */
    *out = inp - f->mean;
}

/**
 * @brief  Gated Complementary high-pass filter with window
 * @param  inp   New input sample.
 * @param  out   Pointer to output (high-passed value = inp – mean).
 * @param  f     Pointer to filter state structure.
 *
 * This filter maintains a running estimate of the local DC level (mean)
 * but only updates it when the signal`s dynamic range over the window
 * is small (below thr).  That way, large transients pass through
 * unaffected, while slow drifts get removed.
 */
void win_compl_hpf_filter_q31(int32_t inp, int32_t *out, win_compl_hpf_q31_t *f)
{
    /* On first sample of a new window, reset min/max and accumulator */
    if (f->smps == 0) {
        f->max = inp;
        f->min = inp;
        f->accum = 0.0f;
    }

    /* Track min and max over the window */
    if (inp > f->max) f->max = inp;
    if (inp < f->min) f->min = inp;

    /* Accumulate sum for potential baseline update */
    f->accum += inp;
    f->smps++;

    /* Once we've collected 'window' samples, decide whether to update baseline */
    if (f->smps >= f->win) {
        float span = f->max - f->min;
        if (span < f->thr) {
            /* Window is 'stable' (no large swings) -> update baseline */
            int32_t avg = f->accum / f->win;
            /* Smoothly incorporate new average: mean <- (mean + avg) / 2 */
            f->mean = (f->mean + avg) >> 1;
        }
        /* Reset for the next window */
        f->smps = 0;
        /* next call will zero accum/min/max automatically */
    }

    /* High-pass output = input minus current DC estimate */
    *out = inp - f->mean;
}

/**
 * @brief  Gated Complementary high-pass filter with window
 * @param  inp   New input sample.
 * @param  out   Pointer to output (high-passed value = inp – mean).
 * @param  f     Pointer to filter state structure.
 *
 * This filter maintains a running estimate of the local DC level (mean)
 * but only updates it when the signal`s dynamic range over the window
 * is small (below thr).  That way, large transients pass through
 * unaffected, while slow drifts get removed.
 */
void win_compl_hpf_filter_q15(int16_t inp, int16_t *out, win_compl_hpf_q15_t *f)
{
    /* On first sample of a new window, reset min/max and accumulator */
    if (f->smps == 0) {
        f->max = inp;
        f->min = inp;
        f->accum = 0.0f;
    }

    /* Track min and max over the window */
    if (inp > f->max) f->max = inp;
    if (inp < f->min) f->min = inp;

    /* Accumulate sum for potential baseline update */
    f->accum += inp;
    f->smps++;

    /* Once we've collected 'window' samples, decide whether to update baseline */
    if (f->smps >= f->win) {
        float span = f->max - f->min;
        if (span < f->thr) {
            /* Window is 'stable' (no large swings) -> update baseline */
            int32_t avg = f->accum / f->win;
            /* Smoothly incorporate new average: mean <- (mean + avg) / 2 */
            f->mean = (f->mean + avg) >> 1;
        }
        /* Reset for the next window */
        f->smps = 0;
        /* next call will zero accum/min/max automatically */
    }

    /* High-pass output = input minus current DC estimate */
    *out = inp - f->mean;
}

/* ======================================================================
 *             Gated Complementary HPF Digital Filter
 * ======================================================================*/
/*
 * ======================================================================
 * @brief   A first-order IIR HPF with drift detection and reset logic.
 *
 * @details Implements an HPF using a complementary LPF structure. The output
 * is calculated based on a 'stable_lpf' state, which represents
 * the signal's baseline.
 *
 * A secondary 'live_lpf' continuously tracks the input signal.
 * The 'stable_lpf' state is frozen if 'live_lpf' diverges from
 * it, passing transients through. If the divergence persists for
 * a set duration (2 * smp2stabilize), the filter assumes a permanent
 * baseline shift and triggers a full re-stabilization.
 *
 * Filter equation:
 * Y'(n) = Y'(n-1) + B * (X(n) - Y'(n-1)) [ LPF state update ]
 * Y(n)  = X(n) - Y'(n)                   [ HPF output       ]
 *
 * @param[in]    inp    [f32] The current input sample.
 * @param[out]   out    [f32] Pointer to the calculated output.
 * @param[inout] f            Pointer to the filter's state structure.
 * ======================================================================
 */
void gated_compl_hpf_filter_f32(float inp, float *out, gated_compl_hpf_f32_t *f)
{
    f->live_lpf -= (f->live_lpf - inp) * f->beta;
    if (++f->smp_processed < f->smp2init) {
       f->stable_lpf = f->live_lpf;
       *out = inp - f->stable_lpf;
       return;
    }

    if (abs_delta_f32(f->live_lpf, f->stable_lpf) < f->thr) {
       /* Set processed samples counter to initialized value */
       f->smp_processed = f->smp2init;
    } else {
       /* If threshold is crossed for double value of the samples
        * to get stabilized - reset samples counter */
       if (f->smp_processed > f->smp2stabilize) {
            f->smp_processed = 0;
            f->live_lpf = f->stable_lpf;
       }
    }
    *out = inp - f->stable_lpf;
}

/*
 * ======================================================================
 * @brief   A first-order IIR HPF with drift detection and reset logic.
 *
 * @details Implements an HPF using a complementary LPF structure. The output
 * is calculated based on a 'stable_lpf' state, which represents
 * the signal's baseline.
 *
 * A secondary 'live_lpf' continuously tracks the input signal.
 * The 'stable_lpf' state is frozen if 'live_lpf' diverges from
 * it, passing transients through. If the divergence persists for
 * a set duration (2 * smp2stabilize), the filter assumes a permanent
 * baseline shift and triggers a full re-stabilization.
 *
 * Filter equation:
 * Y'(n) = Y'(n-1) + B * (X(n) - Y'(n-1)) [ LPF state update ]
 * Y(n)  = X(n) - Y'(n)                   [ HPF output       ]
 *
 * @param[in]    inp    [q31] The current input sample.
 * @param[out]   out    [q31] Pointer to the calculated output.
 * @param[inout] f            Pointer to the filter's state structure.
 * ======================================================================
 */
void gated_compl_hpf_filter_q31(int32_t inp, int32_t *out, gated_compl_hpf_q31_t *f)
{
    int64_t tmp  = ((int64_t)inp) << 16;
    f->live_lpf -= ((f->live_lpf - tmp) * f->beta) >> 15;
    if (++f->smp_processed < f->smp2init) {
       f->stable_lpf = f->live_lpf;
       *out = (int32_t)((tmp - f->stable_lpf) >> 16);
       return;
    }

    if (abs_delta_q31(f->live_lpf, f->stable_lpf) < f->thr) {
       /* Set processed samples counter to initialized value */
       f->smp_processed = f->smp2init;
    } else {
       /* If threshold is crossed for double value of the samples
        * to get stabilized - reset samples counter */
       if (f->smp_processed > f->smp2stabilize) {
            f->smp_processed = 0;
            f->live_lpf = f->stable_lpf;
       }
    }
    *out = (int32_t)((tmp - f->stable_lpf) >> 16);
}

/*
 * ======================================================================
 * @brief   A first-order IIR HPF with drift detection and reset logic.
 *
 * @details Implements an HPF using a complementary LPF structure. The output
 * is calculated based on a 'stable_lpf' state, which represents
 * the signal's baseline.
 *
 * A secondary 'live_lpf' continuously tracks the input signal.
 * The 'stable_lpf' state is frozen if 'live_lpf' diverges from
 * it, passing transients through. If the divergence persists for
 * a set duration (2 * smp2stabilize), the filter assumes a permanent
 * baseline shift and triggers a full re-stabilization.
 *
 * Filter equation:
 * Y'(n) = Y'(n-1) + B * (X(n) - Y'(n-1)) [ LPF state update ]
 * Y(n)  = X(n) - Y'(n)                   [ HPF output       ]
 *
 * @param[in]    inp    [q15] The current input sample.
 * @param[out]   out    [q15] Pointer to the calculated output.
 * @param[inout] f            Pointer to the filter's state structure.
 * ======================================================================
 */
void gated_compl_hpf_filter_q15(int16_t inp, int16_t *out, gated_compl_hpf_q15_t *f)
{
    int32_t tmp = ((int32_t)inp) << 8;
    f->live_lpf -= ((f->live_lpf - tmp) * f->beta) >> 7;
    if (++f->smp_processed < f->smp2init) {
       f->stable_lpf = f->live_lpf;
       *out = (int32_t)((tmp - f->stable_lpf) >> 8);
       return;
    }

    if (abs_delta_q15(f->live_lpf, f->stable_lpf) < f->thr) {
       /* Set processed samples counter to initialized value */
       f->smp_processed = f->smp2init;
    } else {
       /* If threshold is crossed for double value of the samples
        * to get stabilized - reset samples counter */
       if (f->smp_processed > f->smp2stabilize) {
            f->smp_processed = 0;
            f->live_lpf = f->stable_lpf;
       }
    }
    *out = (int32_t)((tmp - f->stable_lpf) >> 8);
}

/*
 * ======================================================================
 *  Smart Complementary HPF
 * ======================================================================
 * @brief   Implementation of a complementary HPF with impulse passthrough
 *          and fast relock using a 3-state controller.
 *
 * @details States:
 *   0 -> RECOVERY & INIT:
 *        - Fast pull-in of the baseline. For the first 'smp2init' samples
 *          the baseline is hard-pressed to the fast tracker (live).
 *        - After that, the baseline continues to pull quickly (≈ β*2),
 *          until the amplitude error |x - baseline| (raw units) drops below 'thr',
 *          then the filter switches to QUIET.
 *
 *   1 -> PULSE:
 *        - The impulse passes while the baseline drifts only slowly (β/16),
 *          i.e. the baseline is effectively near-frozen.
 *        - The end of the impulse is detected by a **small amplitude** condition
 *          observed for 'smp2reset' consecutive samples:
 *              |y_raw|  = |x - baseline| < thr   OR
 *              |y_live| = |x - live    | < thr
 *        - On detection, the baseline **snaps** to 0.5*(x[n] + x[n-1]),
 *          then switches to RECOVERY & INIT.
 *
 *   2 -> QUIET:
 *        - Slow baseline drift with β/16.
 *        - A large output amplitude |y_raw| > thr indicates impulse onset
 *          and switches the state to PULSE.
 *
 * Filter equations (floating baseline):
 *   live  ← live  + β      · (x - live)          // fast tracker
 *   base  ← base  + k_fast · (x - base)          // k_fast ≈ 2·β (clamped)
 *   base  ← base  + k_slow · (x - base)          // k_slow = β/16
 *   y     =  x - base
 *
 * @param[in]    inp    [raw] Current input sample (float).
 * @param[out]   out    [raw] Pointer to HPF output (y = x - baseline).
 * @param[inout] f            Filter state (beta in 0..1 etc.).
 * ======================================================================
 */
void smt_compl_hpf_filter_f32(float inp, float *out, smt_compl_hpf_f32_t *f)
{
    float y_raw = 0, y_live = 0, sat_beta = 0;

    /* fast tracker (live) with β */
    f->live_lpf -= (f->live_lpf - inp) * f->beta;

    switch (f->stm) {
        case 0: {/* RECOVERY & INIT (fast) */
            if (f->smp_processed < f->smp2init) {
                f->smp_processed++;
                /* press baseline to live during INIT */
                f->stable_lpf = f->live_lpf;
            } else {
                /* fast pull: ≈ β*2, but keep < 1 for stability */
                sat_beta = (f->beta * 2.0f < 0.999f) ? (f->beta * 2.0f) : 0.999f;
                f->stable_lpf -= (f->stable_lpf - inp) * sat_beta;

                /* check amplitude error in raw domain */
                const float err_raw = inp - f->stable_lpf;
                if (abs_f32(err_raw) < f->thr) {
                    f->stm = 2; /* -> QUIET */
                    f->smp_processed = 0;
                }
            }
            y_raw = inp - f->stable_lpf;
        } break;
        case 1: { /* PULSE: near-frozen baseline (slow drift β/16) */
            sat_beta = (f->beta * 0.0625f > 0.0f) ? f->beta * 0.0625f : 0.000001f;
            f->stable_lpf -= (f->stable_lpf - inp) * sat_beta;
            y_raw = inp - f->stable_lpf;
            y_live = inp - f->live_lpf;
            if ((abs_f32(y_raw) < f->thr) || (abs_f32(y_live) < f->thr)) {
                if (++f->smp2reset_cnt >= f->smp2reset) {
                    f->smp2reset_cnt = 0;
                    /* snap to average of last two raw samples */
                    f->stable_lpf = (f->prev_inp + inp) * 0.5f;
                    f->live_lpf = f->stable_lpf;
                    f->stm = 0; /* -> RECOVERY & INIT */
                }
            } else {
                f->smp2reset_cnt = 0;
            }
        } break;
        case 2: { /* QUIET: slow drift with β/16; trigger by amplitude */
            sat_beta = (f->beta * 0.0625f > 0.0f) ? f->beta * 0.0625f : 0.000001f;
            f->stable_lpf -= (f->stable_lpf - inp) * sat_beta;
            y_raw = inp - f->stable_lpf;

            if (abs_f32(y_raw) > f->thr) {
                f->stm = 1; /* -> PULSE */
                f->smp2reset_cnt = 0;
            } else {
                /* count samples with same sign to detect baseline shift */
                f->smp_processed = ((inp > 0 && f->prev_inp > 0) || (inp < 0 && f->prev_inp < 0))
                    ? f->smp_processed + 1
                    : f->smp2init;
                if (f->smp_processed - f->smp2init >= f->smp2recovery) {
                    f->smp_processed = f->smp2init;
                    /* snap to live LPF */
                    f->stable_lpf = f->live_lpf;
                }
            }
        } break;
        default: {
            f->stm = 0;
            f->smp_processed = 0;
            f->smp2reset_cnt = 0;
        } break;
    }

    *out = y_raw;
    f->prev_inp = inp;
}


/*
 * ======================================================================
 *  Smart Complementary HPF (q31 raw I/O, Q16.16 baseline/live internally)
 * ======================================================================
 * @brief   q31 implementation of a complementary HPF with impulse passthrough
 *          and fast relock using a 3-state controller.
 *
 * @details States:
 *   0 -> RECOVERY & INIT:
 *        - Fast pull-in of the baseline. For the first 'smp2init' samples
 *          the baseline is hard-pressed to the fast tracker (live).
 *        - After that, the baseline continues to pull quickly (≈ β*2),
 *          until the amplitude error |x - baseline| (raw units) drops below 'thr',
 *          then the filter switches to QUIET.
 *
 *   1 -> PULSE:
 *        - The impulse passes while the baseline drifts only slowly (β/16),
 *          i.e. baseline is effectively near-frozen.
 *        - The end of the impulse is detected by a **small amplitude** condition,
 *          observed for 'smp2reset' consecutive samples:
 *              |y_raw|  = |x - baseline| < thr   OR
 *              |y_live| = |x - live    | < thr
 *        - On detection, the baseline **snaps** to the nearest target:
 *              if |y_live| <= |y_raw|  -> snap to live (Q16.16),
 *              else                    -> snap to 0.5*(x[n] + x[n-1]).
 *          Then switch to RECOVERY & INIT.
 *
 *   2 -> QUIET:
 *        - Slow baseline drift with β/16.
 *        - A large output amplitude |y_raw| > thr indicates impulse onset
 *          and switches the state to PULSE.
 *
 * Filter equations (Q16.16 baseline):
 *   live   += ((x_q - live) * beta_q15) >> 15 // fast tracker
 *   base   += ((x_q - base) * k_q15   ) >> 15 // k = β/16, or ≈β*2 in RECOVERY
 *   y_raw   =  (x_q - base) >> 16             // raw output
 *
 * @param[in]    inp [q31 raw] Current input sample (raw units).
 * @param[out]   out [q31 raw] Pointer to HPF output (y = x - baseline).
 * @param[inout] f             Filter state:
 *                              - beta: Q15 fast coefficient (0..32767)
 *                              - thr:  raw amplitude threshold
 *                              - smp2init: init length in RECOVERY
 *                              - smp2reset: consecutive samples for pulse end
 * ======================================================================
 */
void smt_compl_hpf_filter_q31(int32_t inp, int32_t *out, smt_compl_hpf_q31_t *f)
{
    int32_t y_raw = 0, y_live = 0, sat_beta = 0;
    const int64_t x_q = ((int64_t)inp) << 16; /* Q16.16 */
    /* fast tracker (live) with β */
    f->live_lpf -= ((f->live_lpf - x_q) * f->beta) >> 15;

    switch (f->stm) {
        case 0: { /* RECOVERY & INIT (fast) */
            if (f->smp_processed < f->smp2init) {
                f->smp_processed++;
                /* press baseline to live during INIT */
                f->stable_lpf = f->live_lpf;
            } else {
                /* fast pull: ≈ β*2 */
                sat_beta = (f->beta << 1);
                if (sat_beta > 32767) sat_beta = 32767;
                f->stable_lpf -= ((f->stable_lpf - x_q) * sat_beta) >> 15;
                /* check amplitude error in raw domain */
                const int32_t err_raw = (int32_t)((x_q - f->stable_lpf) >> 16);
                if (abs_q31(err_raw) < f->thr) {
                    f->stm = 2; /* -> QUIET */
                    f->smp_processed = 0;
                }
            }
            y_raw = (int32_t)((x_q - f->stable_lpf) >> 16);
        } break;
        case 1: { /* PULSE: near-frozen baseline (slow drift β/16) */
            sat_beta = (f->beta >> 4);
            if (sat_beta < 1) sat_beta = 1;
            f->stable_lpf -= ((f->stable_lpf - x_q) * sat_beta) >> 15;
            y_raw = (int32_t)((x_q - f->stable_lpf) >> 16);
            y_live = (int32_t)((x_q - f->live_lpf) >> 16);
            /* amplitude-based end-of-pulse with consecutive-samples hysteresis */
            if ((abs_q31(y_raw) < f->thr) || (abs_q31(y_live) < f->thr)) {
                if (++f->smp2reset_cnt >= f->smp2reset) {
                    f->smp2reset_cnt = 0;
                    /* snap to average of last two raw samples */
                    const int32_t target_raw = (f->prev_inp + inp) >> 1;
                    f->stable_lpf = ((int64_t)target_raw) << 16;
                    f->live_lpf = f->stable_lpf;
                    f->stm = 0; /* -> RECOVERY & INIT */
                }
            } else {
                f->smp2reset_cnt = 0;
            }
        } break;
        case 2: { /* QUIET: slow drift with β/16; trigger by amplitude */
            sat_beta = (f->beta >> 4);
            if (sat_beta < 1) sat_beta = 1;
            f->stable_lpf -= ((f->stable_lpf - x_q) * sat_beta) >> 15;
            y_raw = (int32_t)((x_q - f->stable_lpf) >> 16);
            if (abs_q31(y_raw) > f->thr) {
                f->stm = 1; /* -> PULSE */
                f->smp2reset_cnt = 0;
            } else {
                /* count samples with same sign to detect baseline shift */
                f->smp_processed = ((inp > 0 && f->prev_inp > 0) || (inp < 0 && f->prev_inp < 0))
                    ? f->smp_processed + 1
                    : f->smp2init;
                if (f->smp_processed - f->smp2init >= f->smp2recovery) {
                    f->smp_processed = f->smp2init;
                    /* snap to live LPF */
                    f->stable_lpf = f->live_lpf;
                }
            }
        } break;
        default: {
            f->stm = 0;
            f->smp_processed = 0;
            f->smp2reset_cnt = 0;
        } break;
    }

    *out = y_raw;
    f->prev_inp = inp;
}

/*
 * ======================================================================
 *  Smart Complementary HPF (Q15 raw I/O, Q8.8 baseline/live internally)
 * ======================================================================
 * @brief   q15 implementation of a complementary HPF with impulse passthrough
 *          and fast relock using a 3-state controller.
 *
 * @details States:
 *   0 -> RECOVERY & INIT:
 *        - Fast pull-in of the baseline. For the first 'smp2init' samples
 *          the baseline is hard-pressed to the fast tracker (live).
 *        - After that, the baseline continues to pull quickly (≈ β*2),
 *          until the amplitude error |x - baseline| (raw units) drops below 'thr',
 *          then the filter switches to QUIET.
 *
 *   1 -> PULSE:
 *        - The impulse passes while the baseline drifts only slowly (β/16),
 *          i.e. baseline is effectively near-frozen.
 *        - The end of the impulse is detected by a **small amplitude** condition,
 *          observed for 'smp2reset' consecutive samples:
 *              |y_raw|  = |x - baseline| < thr   OR
 *              |y_live| = |x - live    | < thr
 *        - On detection, the baseline **snaps** to the nearest target:
 *              if |y_live| <= |y_raw|  -> snap to live (Q8.8),
 *              else                    -> snap to 0.5*(x[n] + x[n-1]).
 *          Then switch to RECOVERY & INIT.
 *
 *   2 -> QUIET:
 *        - Slow baseline drift with β/16.
 *        - A large output amplitude |y_raw| > thr indicates impulse onset
 *          and switches the state to PULSE.
 *
 * Filter equations (Q8.8 baseline):
 *   live   += ((x_q - live) * beta_q8) >>  7   // fast tracker
 *   base   += ((x_q - base) * k_q8   ) >>  7   // k = β/16, or ≈β*2 in RECOVERY
 *   y_raw   =  (x_q - base) >>  8              // raw output
 *
 * @param[in]    inp [q15 raw] Current input sample (raw units).
 * @param[out]   out [q15 raw] Pointer to HPF output (y = x - baseline).
 * @param[inout] f             Filter state:
 *                             - beta: Q8 fast coefficient (0..127)
 *                             - thr:  raw amplitude threshold
 *                             - smp2init: init length in RECOVERY
 *                             - smp2reset: consecutive samples for pulse end
 * ======================================================================
 */
void smt_compl_hpf_filter_q15(int16_t inp, int16_t *out, smt_compl_hpf_q15_t *f)
{
    int16_t y_raw = 0, y_live = 0, sat_beta = 0;
    const int32_t x_q = ((int32_t)inp) << 8; /* Q8.8 */
    /* fast tracker (live) with β */
    f->live_lpf -= ((f->live_lpf - x_q) * f->beta) >>  7;

    switch (f->stm) {
        case 0: { /* RECOVERY & INIT (fast) */
            if (f->smp_processed < f->smp2init) {
                f->smp_processed++;
                /* press baseline to live during INIT */
                f->stable_lpf = f->live_lpf;
            } else {
                /* fast pull: ≈ β*2 */
                sat_beta = (f->beta << 1);
                if (sat_beta > 127) sat_beta = 127;
                f->stable_lpf -= ((f->stable_lpf - x_q) * sat_beta) >>  7;
                /* check amplitude error in raw domain */
                const int16_t err_raw = (int16_t)((x_q - f->stable_lpf) >>  8);
                if (abs_q15(err_raw) < f->thr) {
                    f->stm = 2; /* -> QUIET */
                    f->smp_processed = 0;
                }
            }
            y_raw = (int16_t)((x_q - f->stable_lpf) >>  8);
        } break;
        case 1: { /* PULSE: near-frozen baseline (slow drift β/16) */
            sat_beta = (f->beta >> 4);
            if (sat_beta < 1) sat_beta = 1;
            f->stable_lpf -= ((f->stable_lpf - x_q) * sat_beta) >> 7;
            y_raw = (int16_t)((x_q - f->stable_lpf) >> 8);
            y_live = (int16_t)((x_q - f->live_lpf) >> 8);
            /* amplitude-based end-of-pulse with consecutive-samples hysteresis */
            if ((abs_q15(y_raw) < f->thr) || (abs_q15(y_live) < f->thr)) {
                if (++f->smp2reset_cnt >= f->smp2reset) {
                    f->smp2reset_cnt = 0;
                    /* snap to average of last two raw samples */
                    const int16_t target_raw = (f->prev_inp + inp) >> 1;
                    f->stable_lpf = ((int32_t)target_raw) << 8;
                    f->live_lpf = f->stable_lpf;
                    f->stm = 0; /* -> RECOVERY & INIT */
                }
            } else {
                f->smp2reset_cnt = 0;
            }
        } break;
        case 2: { /* QUIET: slow drift with β/16; trigger by amplitude */
            sat_beta = (f->beta >> 4);
            if (sat_beta < 1) sat_beta = 1;
            f->stable_lpf -= ((f->stable_lpf - x_q) * sat_beta) >> 7;
            y_raw = (int16_t)((x_q - f->stable_lpf) >> 8);
            if (abs_q15(y_raw) > f->thr) {
                f->stm = 1; /* -> PULSE */
                f->smp2reset_cnt = 0;
            } else {
                /* count samples with same sign to detect baseline shift */
                f->smp_processed = ((inp > 0 && f->prev_inp > 0) || (inp < 0 && f->prev_inp < 0))
                    ? f->smp_processed + 1
                    : f->smp2init;
                if (f->smp_processed - f->smp2init >= f->smp2recovery) {
                    f->smp_processed = f->smp2init;
                    /* snap to live LPF */
                    f->stable_lpf = f->live_lpf;
                }
            }
        } break;
        default: {
            f->stm = 0;
            f->smp_processed = 0;
            f->smp2reset_cnt = 0;
        } break;
    }

    *out = y_raw;
    f->prev_inp = inp;
}

/* ======================================================================
 *                   Exponential Moving Average Filter
 * ======================================================================*/
/* ======================================================================
 * Exponential moving average filter with integer arithmetic
 * ======================================================================*/
void ema_filter_q15(int16_t inp, int16_t *out, ema_filter_q15_t *fb)
{
    if (fb->n < fb->nmax) {
        fb->n++;
    }
    fb->mean += (inp - fb->mean) / fb->n;
    *out = fb->mean;
}

/* ======================================================================
 * Exponential moving average filter with integer arithmetic
 * ======================================================================*/
void ema_filter_q31(int32_t inp, int32_t *out, ema_filter_q31_t *fb)
{
    if (fb->n < fb->nmax) {
        fb->n++;
    }
    fb->mean += (inp - fb->mean) / fb->n;
    *out = fb->mean;
}

/* ======================================================================
 * Exponential moving average filter with floating point arithmetic
 * ======================================================================*/
void ema_filter_f32(float inp, float *out, ema_filter_f32_t *fb)
{
    if (fb->n < fb->nmax) {
        fb->n++;
    }
    fb->mean += (inp - fb->mean) / fb->n;
    *out = fb->mean;
}

/* ======================================================================
 * Exponential moving average filter with integer arithmetic
 * Reset the filter state
 * ======================================================================*/
void ema_filter_q15_reset(ema_filter_q15_t *fb)
{
    fb->n    = 0;
    fb->mean = 0;
}

/* ======================================================================
 * Exponential moving average filter with integer arithmetic
 * Reset the filter state
 * ======================================================================*/
void ema_filter_q31_reset(ema_filter_q31_t *fb)
{
    fb->n    = 0;
    fb->mean = 0;
}

/* ======================================================================
 * Exponential moving average filter with integer arithmetic
 * Reset the filter state
 * ======================================================================*/
void ema_filter_f32_reset(ema_filter_f32_t *fb)
{
    fb->n    = 0;
    fb->mean = 0;
}

/* ======================================================================
 *           AMA-DCF Adaptive Moving Average DC Filter
 * ======================================================================*/
/* ======================================================================
 * @brief Adaptive Moving Average + IIR LPF DC Filter (AMA-DCF) in Q15
 *
 * This filter uses two parallel approaches to estimate the DC component:
 *   1) A Moving Average (MA) filter that produces ma_out.
 *   2) A single-pole IIR filter (lpf_out) controlled by the coefficient lpf_beta,
 *      producing an additional DC estimate (lpf_q31).
 *
 * Algorithm:
 *   1) For each new input sample 'inp':
 *      a) ma_filter_q15() computes ma_out (the moving average).
 *      b) lpf_out is updated via a first-order IIR:
 *         lpf_out -= ( (lpf_out - (inp << 8)) * lpf_beta ) >> 7
 *         then lpf_q15 = (int32_t)(lpf_out >> 16) translates it back to Q15.
 *
 *   2) Compare ma_out and lpf_q15:
 *      - If their difference (dc_diff) is greater than f->ref_thr, reset f->dc_cross to 0.
 *      - Otherwise (difference <= ref_thr), increment f->dc_cross by 1.
 *      - If f->dc_cross exceeds 4, reset it to 0 and set f->ref = ma_out.
 *        This means if both MA and the IIR filter agree (dc_diff < ref_thr)
 *        for several consecutive samples, the main reference (f->ref) is updated.
 *
 *   3) The filter output is (inp - f->ref), i.e. removing the DC component
 *      estimated by ma_out (when it is stably close to the IIR estimate).
 *
 * Tuning Parameters:
 *   - f->ref_thr: threshold for the difference between MA and the IIR estimate.
 *                 If the difference is above this threshold, the agreement counter
 *                 (f->dc_cross) is reset.
 *   - f->dc_cross: counter for consecutive "agreement" samples. Once it exceeds threshold,
 *     f->ref is snapped to ma_out.
 *   - f->lpf_beta: speed of the IIR filter (0 < lpf_beta < 1 << 7).
 *     The higher the value, the more quickly lpf_out reacts to changes.
 *
 * This hybrid of MA and IIR filtering provides more robust detection of DC offsets,
 * only resetting the reference (f->ref) when both estimates (MA and IIR) remain
 * sufficiently close for several samples in a row.
 * ====================================================================== */
void ama_dc_filter_q15(int16_t inp, int16_t *out, ama_dcf_q15_t *f)
{
    /* 1) Obtain DC component */
    /* 1a) Apply the MA filter to obtain DC estimate (ma_out). */
    int16_t ma_out = 0;
    ma_filter_q15(inp, &ma_out, f->maf);

    /* 1b) Apply IIR LP filter to obtain DC estimate (lpf_ref). */
    int32_t tmp = ((int32_t)inp) << 8;
    f->lpf_out -= ((f->lpf_out - tmp) * f->lpf_beta) >> 7;
    int16_t lpf_q15 = (int16_t)(f->lpf_out >> 8);

    /* 2) Compare LPF out to MA out and if it's in range reset reference */
    int32_t dc_diff = abs_delta_q15(ma_out, lpf_q15);
    if (dc_diff > f->ref_thr) {
        if (++f->dc_fail_cnt >= f->dc_fail_thr) {
            f->dc_fail_cnt = 0;
            f->dc_cross_cnt = 0;
        }
    } else {
        f->dc_cross_cnt++;
        f->dc_fail_cnt = 0;
    }
    if (f->dc_cross_cnt > f->dc_cross_thr || *out > (inp + f->ref_thr)) {
        f->dc_cross_cnt = 0;
        f->dc_fail_cnt = 0;
        f->ref = ma_out;
    }

    /* 3) Subtract the current ref to produce the DC-removed output. */
    *out = inp - f->ref;
}

/* ======================================================================
 * @brief Adaptive Moving Average + IIR LPF DC Filter (AMA-DCF) in Q15
 *
 * This filter uses two parallel approaches to estimate the DC component:
 *   1) A Moving Average (MA) filter that produces ma_out.
 *   2) A single-pole IIR filter (lpf_out) controlled by the coefficient lpf_beta,
 *      producing an additional DC estimate (lpf_q15).
 *
 * Algorithm:
 *   1) For each new input sample 'inp':
 *      a) ma_filter_q15() computes ma_out (the moving average).
 *      b) lpf_out is updated via a first-order IIR:
 *         lpf_out -= ( (lpf_out - (inp << 8)) * lpf_beta ) >> 7
 *         then lpf_q31 = (int32_t)(lpf_out >> 8) translates it back to Q15.
 *
 *   2) Compare ma_out and lpf_q151:
 *      - If their difference (dc_diff) is greater than f->ref_thr, reset f->dc_cross to 0.
 *      - Otherwise (difference <= ref_thr), increment f->dc_cross by 1.
 *      - If f->dc_cross exceeds 4, reset it to 0 and set f->ref = ma_out.
 *        This means if both MA and the IIR filter agree (dc_diff < ref_thr)
 *        for several consecutive samples, the main reference (f->ref) is updated.
 *
 *   3) The filter output is (inp - f->ref), i.e. removing the DC component
 *      estimated by ma_out (when it is stably close to the IIR estimate).
 *
 * Tuning Parameters:
 *   - f->ref_thr: threshold for the difference between MA and the IIR estimate.
 *                 If the difference is above this threshold, the agreement counter
 *                 (f->dc_cross) is reset.
 *   - f->dc_cross: counter for consecutive "agreement" samples. Once it exceeds threshold,
 *     f->ref is snapped to ma_out.
 *   - f->lpf_beta: speed of the IIR filter (0 < lpf_beta < 1 << 7).
 *     The higher the value, the more quickly lpf_out reacts to changes.
 *
 * This hybrid of MA and IIR filtering provides more robust detection of DC offsets,
 * only resetting the reference (f->ref) when both estimates (MA and IIR) remain
 * sufficiently close for several samples in a row.
 * ====================================================================== */
void ama_dc_filter_q31(int32_t inp, int32_t *out, ama_dcf_q31_t *f)
{
    /* 1) Obtain DC component */
    /* 1a) Apply the MA filter to obtain DC estimate (ma_out). */
    int32_t ma_out = 0;
    ma_filter_q31(inp, &ma_out, f->maf);

    /* 1b) Apply IIR LP filter to obtain DC estimate (lpf_ref). */
    int64_t tmp = ((int64_t)inp) << 16;
    f->lpf_out -= ((f->lpf_out - tmp) * f->lpf_beta) >> 15;
    int32_t lpf_q31 = (int32_t)(f->lpf_out >> 16);

    /* 2) Compare LPF out to MA out and if it's in range reset reference */
    int32_t dc_diff = abs_delta_q31(ma_out, lpf_q31);
    if (dc_diff > f->ref_thr) {
        if (++f->dc_fail_cnt >= f->dc_fail_thr) {
            f->dc_fail_cnt  = 0;
            f->dc_cross_cnt = 0;
        }
    } else {
        f->dc_cross_cnt++;
        f->dc_fail_cnt = 0;
    }
    if (f->dc_cross_cnt > f->dc_cross_thr || *out > (inp + f->ref_thr)) {
        f->dc_cross_cnt = 0;
        f->dc_fail_cnt  = 0;
        f->ref = ma_out;
    }

    /* 3) Subtract the current ref to produce the DC-removed output. */
    *out = inp - f->ref;
}

/* ======================================================================
 * @brief Adaptive Moving Average + IIR LPF DC Filter (AMA-DCF) in Float F32
 *
 * This filter uses two parallel approaches to estimate the DC component:
 *   1) A Moving Average (MA) filter that produces ma_out.
 *   2) A single-pole IIR filter (lpf_out) controlled by the coefficient lpf_beta
 *
 * Algorithm:
 *   1) For each new input sample 'inp':
 *      a) ma_filter_q31() computes ma_out (the moving average).
 *      b) lpf_out is updated via a first-order IIR:
 *         lpf_out -= (lpf_out - inp) * lpf_beta
 *
 *   2) Compare ma_out and lpf_out:
 *      - If their difference (dc_diff) is greater than f->ref_thr, reset f->dc_cross to 0.
 *      - Otherwise (difference <= ref_thr), increment f->dc_cross by 1.
 *      - If f->dc_cross exceeds 4, reset it to 0 and set f->ref = ma_out.
 *        This means if both MA and the IIR filter agree (dc_diff < ref_thr)
 *        for several consecutive samples, the main reference (f->ref) is updated.
 *
 *   3) The filter output is (inp - f->ref), i.e. removing the DC component
 *      estimated by ma_out (when it is stably close to the IIR estimate).
 *
 * Tuning Parameters:
 *   - f->ref_thr: threshold for the difference between MA and the IIR estimate.
 *                 If the difference is above this threshold, the agreement counter
 *                 (f->dc_cross) is reset.
 *   - f->dc_cross: counter for consecutive "agreement" samples. Once it exceeds threshold,
 *     f->ref is snapped to ma_out.
 *   - f->lpf_beta: speed of the IIR filter (0 < lpf_beta < 1).
 *     The higher the value, the more quickly lpf_out reacts to changes.
 *
 * This hybrid of MA and IIR filtering provides more robust detection of DC offsets,
 * only resetting the reference (f->ref) when both estimates (MA and IIR) remain
 * sufficiently close for several samples in a row.
 * ====================================================================== */
void ama_dc_filter_f32(float inp, float *out, ama_dcf_f32_t *f)
{
    /* 1) Obtain DC component */
    /* 1a) Apply the MA filter to obtain DC estimate (ma_out). */
    float ma_out = 0;
    ma_filter_f32(inp, &ma_out, f->maf);

    /* 1b) Apply IIR LP filter to obtain DC estimate (lpf_ref). */
    f->lpf_out -= (f->lpf_out - inp) * f->lpf_beta;

    /* 2) Compare LPF out to MA out and if it's in range reset reference */
    int32_t dc_diff = abs_delta_f32(ma_out, f->lpf_out);
    if (dc_diff > f->ref_thr) {
        if (++f->dc_fail_cnt >= f->dc_fail_thr) {
            f->dc_fail_cnt = 0;
            f->dc_cross_cnt = 0;
        }
    } else {
        f->dc_cross_cnt++;
        f->dc_fail_cnt = 0;
    }
    if (f->dc_cross_cnt > f->dc_cross_thr || *out > (inp + f->ref_thr)) {
        f->dc_cross_cnt = 0;
        f->dc_fail_cnt = 0;
        f->ref = ma_out;
    }

    /* 3) Subtract the current ref to produce the DC-removed output. */
    *out = inp - f->ref;
}

/* ======================================================================
 *                        Moving Average Filter
 * ======================================================================*/
/* ======================================================================
 * Moving average filter with integer arithmetic
 * MA: Y(n) = (X(n) + X(n-1) + ... + X(n-(N-1)))/N
 *
 * buf_size should be a power of 2 for more efficient division
 * N is the window size (stored in buf_size)
 * recommended buf_size = 8 or 16
 * ======================================================================*/
void ma_filter_q15(int16_t inp, int16_t *out, ma_filter_q15_t *fb)
{
    fb->sum = fb->sum - fb->buf[fb->idx] + inp;
    fb->buf[fb->idx++] = inp;
    if (fb->idx == fb->win)
        fb->idx = 0;

    *out = (int16_t)(fb->sum / fb->win);
}

/* ======================================================================
 * Moving average filter with integer arithmetic
 * MA: Y(n) = (X(n) + X(n-1) + ... + X(n-(N-1)))/N
 *
 * buf_size should be a power of 2 for more efficient division
 * N is the window size (stored in buf_size)
 * recommended buf_size = 8 or 16
 * ======================================================================*/
void ma_filter_q31(int32_t inp, int32_t *out, ma_filter_q31_t *fb)
{
    fb->sum = fb->sum - fb->buf[fb->idx] + inp;
    fb->buf[fb->idx++] = inp;
    if (fb->idx == fb->win)
        fb->idx = 0;

    *out = (int32_t)(fb->sum / fb->win);
}

/* ======================================================================
 * Moving average filter with floating point arithmetic
 * MA: Y(n) = (X(n) + X(n-1) + ... + X(n-(N-1)))/N
 *
 * N is the window size (stored in buf_size)
 * recommended buf_size = 8 or 16
 * ======================================================================*/
void ma_filter_f32(float inp, float *out, ma_filter_f32_t *fb)
{
    fb->sum = fb->sum - fb->buf[fb->idx] + inp;
    fb->buf[fb->idx++] = inp;
    if (fb->idx == fb->win)
        fb->idx = 0;
    *out = fb->sum / fb->win;
}

/* ======================================================================
 *                              FIR Filter
 * ======================================================================*/
/* ======================================================================
 * Coefficients might be calculated using the following Python code:
 * ======================================================================*/
void fir_put_f32(fir_f32_t* f, float input) {
    f->history[f->idx++] = input;
    if (f->idx == f->taps)
        f->idx = 0;
}

/* ======================================================================
 * ======================================================================*/
float fir_get_f32(fir_f32_t* f) {
    float acc = 0;
    for (int16_t i = f->idx, j = 0; j < f->taps; ++j) {
        i = (i == 0) ? f->taps - 1 : i - 1;
        acc += (int32_t)f->history[i] * f->coeffs[j];
    };
    return acc;
}

/* ======================================================================
 * ======================================================================*/
void fir_put_q15(fir_q15_t* f, int16_t input) {
    f->history[f->idx++] = input;
    if (f->idx == f->taps)
        f->idx = 0;
}

/* ======================================================================
 * ======================================================================*/
int16_t fir_get_q15(fir_q15_t* f) {
    int32_t acc = 0;
    for (int16_t i = f->idx, j = 0; j < f->taps; ++j) {
        i = (i == 0) ? f->taps - 1 : i - 1;
        acc += (int32_t)f->history[i] * f->coeffs[j];
    };
    return acc >> 15;
}

/* ======================================================================
 * ======================================================================*/
void fir_put_q31(fir_q31_t* f, int32_t input) {
    f->history[f->idx++] = input;
    if (f->idx == f->taps)
        f->idx = 0;
}

/* ======================================================================
 * ======================================================================*/
int16_t fir_get_q31(fir_q31_t* f) {
    int64_t acc = 0;
    for (uint16_t i = f->idx, j = 0; j < f->taps; ++j) {
        i = (i == 0) ? f->taps - 1 : i - 1;
        acc += (int64_t)f->history[i] * f->coeffs[j];
    };
    return acc >> 31;
}

/* ======================================================================
 *                          Median Filter
 * ======================================================================*/
/* ======================================================================
 * Median filter with floating point arithmetic
 * Takes 3 samples and outputs middle value
 * Used for spike/outlier removal
 *
 * Window size is fixed at 3 samples
 * Output is always one of the input values
 * ======================================================================*/
void median_filter_f32(float inp, float *out, median_filter_f32_t *fb) {
    if (fb->cnt < 3) {
        *out = inp;
        fb->data[fb->cnt++] = inp;
        return;
    }
    fb->data[0] = fb->data[1];
    fb->data[1] = fb->data[2];
    fb->data[2] = inp;
    if ((fb->data[0] <= fb->data[1]) && (fb->data[0] <= fb->data[2])) {
        *out = (fb->data[1] <= fb->data[2]) ? fb->data[1] : fb->data[2];
        return;
    }
    if ((fb->data[1] <= fb->data[0]) && (fb->data[1] <= fb->data[2])) {
        *out = (fb->data[0] <= fb->data[2]) ? fb->data[0] : fb->data[2];
        return;
    }
    *out = (fb->data[0] <= fb->data[1]) ? fb->data[0] : fb->data[1];
}

/* ======================================================================
 * Median filter with integer arithmetic
 * Takes 3 samples and outputs middle value
 * Used for spike/outlier removal
 *
 * Window size is fixed at 3 samples
 * Output is always one of the input values
 * ======================================================================*/
void median_filter_q31(int32_t inp, int32_t *out, median_filter_q31_t *fb)
{
    if (fb->cnt < 3) {
        *out = inp;
        fb->data[fb->cnt++] = inp;
        return;
    }
    fb->data[0] = fb->data[1];
    fb->data[1] = fb->data[2];
    fb->data[2] = inp;
    if ((fb->data[0] <= fb->data[1]) && (fb->data[0] <= fb->data[2])) {
        *out = (fb->data[1] <= fb->data[2]) ? fb->data[1] : fb->data[2];
        return;
    }
    if ((fb->data[1] <= fb->data[0]) && (fb->data[1] <= fb->data[2])) {
        *out = (fb->data[0] <= fb->data[2]) ? fb->data[0] : fb->data[2];
        return;
    }
    *out = (fb->data[0] <= fb->data[1]) ? fb->data[0] : fb->data[1];
}

/* ======================================================================
 * Median filter with integer arithmetic
 * Takes 3 samples and outputs middle value
 * Used for spike/outlier removal
 *
 * Window size is fixed at 3 samples
 * Output is always one of the input values
 * ======================================================================*/
void median_filter_q15(int16_t inp, int16_t *out, median_filter_q15_t *fb)
{
    if (fb->cnt < 3) {
        *out = inp;
        fb->data[fb->cnt++] = inp;
        return;
    }
    fb->data[0] = fb->data[1];
    fb->data[1] = fb->data[2];
    fb->data[2] = inp;
    if ((fb->data[0] <= fb->data[1]) && (fb->data[0] <= fb->data[2])) {
        *out = (fb->data[1] <= fb->data[2]) ? fb->data[1] : fb->data[2];
        return;
    }
    if ((fb->data[1] <= fb->data[0]) && (fb->data[1] <= fb->data[2])) {
        *out = (fb->data[0] <= fb->data[2]) ? fb->data[0] : fb->data[2];
        return;
    }
    *out = (fb->data[0] <= fb->data[1]) ? fb->data[0] : fb->data[1];
}

/* ======================================================================
 *                          Square of the values
 * ======================================================================*/
/* ======================================================================
 * Square calculation using trapezoidal method with integer arithmetic
 * Square = sum((X[n] + X[n-1) + ... + X(n-(N-1))) * ts / 2
 *
 * buf_size (pnt) should be a power of 2 for more efficient calculation
 * N is the window size (stored in pnt)
 * recommended pnt = 8 or 16
 * ts - time step in milliseconds
 * ======================================================================*/
void cyclic_square_q31(int32_t inp, int64_t *out, cyclic_square_q31_t *fb)
{
    inp = abs_q31(inp);
    fb->sum -= fb->buf[fb->idx];
    fb->sum += inp;
    fb->buf[fb->idx] = inp;
    if (++fb->idx == fb->pnt)
        fb->idx = 0;
    *out = (fb->sum * fb->ts) >> 1;
}

/* ======================================================================
 * Square calculation using trapezoidal method with integer arithmetic
 * Square = sum((X[n] + X[n-1) + ... + X(n-(N-1))) * ts / 2
 *
 * buf_size (pnt) should be a power of 2 for more efficient calculation
 * N is the window size (stored in pnt)
 * recommended pnt = 8 or 16
 * ts - time step in milliseconds
 * ======================================================================*/
void cyclic_square_q15(int16_t inp, int32_t *out, cyclic_square_q15_t *fb)
{
    inp = abs_q15(inp);
    fb->sum -= fb->buf[fb->idx];
    fb->sum += inp;
    fb->buf[fb->idx] = inp;
    if (++fb->idx == fb->pnt)
        fb->idx = 0;
    *out = (fb->sum * fb->ts) >> 1;
}

/* ======================================================================
 * Square calculation using trapezoidal method with floating point arithmetic
 * Square = sum((X[n] + X[n-1) + ... + X(n-(N-1))) * ts / 2
 *
 * buf_size (pnt) should be a power of 2 for more efficient calculation
 * N is the window size (stored in pnt)
 * recommended pnt = 8 or 16
 * ts - time step in milliseconds
 * ======================================================================*/
void cyclic_square(float inp, float *out, cyclic_square_f32_t *fb)
{
    inp = abs_f32(inp);
    fb->sum -= fb->buf[fb->idx];
    fb->sum += inp;
    fb->buf[fb->idx] = inp;
    if (++fb->idx == fb->pnt)
        fb->idx = 0;
    *out = fb->sum * fb->ts / 2;
}

/* ======================================================================
 *                   Autocorrelation Function (ACF)
 * ======================================================================*/
#ifndef ACF_MIN_WIN
#define ACF_MIN_WIN 16u
#endif

/* ======================================================================
 * Raw ACF (q15), unbiased, symmetric fill: size(acf) = 2 * max_lag - 1
 * r[0] at center, mirrored values for +/-lag
 * NOTE: "raw" here means no DC removal, but unbiased -> divide by (N-lag)
 * @param signal Pointer to the input signal buffer.
 * @param acf Pointer to the output buffer for the ACF result.
 * @param max_lag The maximum lag (e.g., 64).
 * @param win_size The analysis window size (e.g., 128).
 * ======================================================================*/
void acf_sym_unbiased_q15(int16_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size)
{
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);

    const uint16_t center = (uint16_t)(max_lag - 1U);

    /* lag = 0 */
    int64_t acc = 0;
    for (uint16_t i = 0; i < win_size; i++) {
        acc += (int64_t)signal[i] * signal[i];
    }
    acf[center] = (int32_t)(acc / win_size);

    /* lags 1..max_lag-1, symmetric fill */
    uint16_t neg = (uint16_t)(center - 1U);
    uint16_t pos = (uint16_t)(center + 1U);

    for (uint16_t lag = 1; lag < max_lag; lag++, neg--, pos++) {
        uint16_t L = (uint16_t)(win_size - lag);
        acc = 0;
        for (uint16_t i = 0; i < L; i++) {
            acc += (int64_t)signal[i] * signal[i + lag];
        }
        int64_t v = acc / (int64_t)L;
        acf[pos] =(v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        acf[neg] = acf[pos];
    }
}

/* ======================================================================
 * Raw ACF (q15), unbiased, non-symmetric: size(acf) = max_lag
 * r[0..max_lag-1] for lag = 0..max_lag-1
 * @param signal Pointer to the input signal buffer.
 * @param acf Pointer to the output buffer for the ACF result.
 * @param max_lag The maximum lag (e.g., 64).
 * @param win_size The analysis window size (e.g., 128).
 * ======================================================================*/
void acf_unbiased_q15(int16_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size)
{
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);

    for (uint16_t lag = 0; lag < max_lag; lag++) {
        uint16_t L = (uint16_t)(win_size - lag);
        int64_t acc = 0;
        for (uint16_t i = 0; i < L; i++) {
            acc += (int64_t)signal[i] * signal[i + lag];
        }
        int64_t v = acc / (int64_t)L;
        acf[lag] =(v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
    }
}

/* ======================================================================
 * Raw ACF (q31), unbiased, symmetric fill: size(acf) = 2 * max_lag - 1
 * r[0] at center, mirrored values for +/-lag
 * NOTE: "raw" here means no DC removal, but unbiased -> divide by (N-lag)
 * @param signal Pointer to the input signal buffer.
 * @param acf Pointer to the output buffer for the ACF result.
 * @param max_lag The maximum lag (e.g., 64).
 * @param win_size The analysis window size (e.g., 128).
 * ======================================================================*/
void acf_sym_unbiased_q31(int32_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size)
{
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);

    const uint16_t center = (uint16_t)(max_lag - 1U);

    /* lag = 0 */
    int64_t acc = 0;
    for (uint16_t i = 0; i < win_size; i++) {
        acc += (int64_t)signal[i] * signal[i];
    }
    acf[center] = (int32_t)(acc / win_size);

    /* lags 1..max_lag-1, symmetric fill */
    uint16_t neg = (uint16_t)(center - 1U);
    uint16_t pos = (uint16_t)(center + 1U);

    for (uint16_t lag = 1; lag < max_lag; lag++, neg--, pos++) {
        uint16_t L = (uint16_t)(win_size - lag);
        acc = 0;
        for (uint16_t i = 0; i < L; i++) {
            acc += (int64_t)signal[i] * signal[i + lag];
        }
        int64_t v = acc / (int64_t)L;
        acf[pos] =(v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        acf[neg] = acf[pos];
    }
}

/* ======================================================================
 * Raw ACF (q31), unbiased, non-symmetric: size(acf) = max_lag
 * r[0..max_lag-1] for lag = 0..max_lag-1
 * @param signal Pointer to the input signal buffer.
 * @param acf Pointer to the output buffer for the ACF result.
 * @param max_lag The maximum lag (e.g., 64).
 * @param win_size The analysis window size (e.g., 128).
 * ======================================================================*/
void acf_unbiased_q31(int32_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size)
{
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);

    for (uint16_t lag = 0; lag < max_lag; lag++) {
        uint16_t L = (uint16_t)(win_size - lag);
        int64_t acc = 0;
        for (uint16_t i = 0; i < L; i++) {
            acc += (int64_t)signal[i] * signal[i + lag];
        }
        int64_t v = acc / (int64_t)L;
        acf[lag] = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
    }
}

/* ======================================================================
 * Raw ACF (f32), unbiased, symmetric fill: size(acf) = 2 * max_lag - 1
 * r[0] at center, mirrored values for +/-lag
 * NOTE: "raw" here means no DC removal, but unbiased -> divide by (N-lag)
 * @param signal Pointer to the input signal buffer.
 * @param acf Pointer to the output buffer for the ACF result.
 * @param max_lag The maximum lag (e.g., 64).
 * @param win_size The analysis window size (e.g., 128).
 * ======================================================================*/
void acf_sym_unbiased_f32(float *signal, float *acf, uint16_t max_lag, uint16_t win_size)
{
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);

    const uint16_t center = (uint16_t)(max_lag - 1U);

    /* lag = 0 */
    float acc = 0;
    for (uint16_t i = 0; i < win_size; i++) {
        acc += signal[i] * signal[i];
    }
    acf[center] = acc / (float)win_size;

    /* lags 1..max_lag-1, symmetric fill */
    uint16_t neg = (uint16_t)(center - 1U);
    uint16_t pos = (uint16_t)(center + 1U);

    for (uint16_t lag = 1; lag < max_lag; lag++, neg--, pos++) {
        uint16_t L = (uint16_t)(win_size - lag);
        acc = 0;
        for (uint16_t i = 0; i < L; i++) {
            acc += signal[i] * signal[i + lag];
        }
        float r = acc / (float)L;
        acf[pos] = r;
        acf[neg] = r;
    }
}

/* ======================================================================
 * Raw ACF (f32), unbiased, non-symmetric: size(acf) = max_lag
 * r[0..max_lag-1] for lag = 0..max_lag-1
 * @param signal Pointer to the input signal buffer.
 * @param acf Pointer to the output buffer for the ACF result.
 * @param max_lag The maximum lag (e.g., 64).
 * @param win_size The analysis window size (e.g., 128).
 * ======================================================================*/
void acf_unbiased_f32(float *signal, float *acf, uint16_t max_lag, uint16_t win_size)
{
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);

    for (uint16_t lag = 0; lag < max_lag; lag++) {
        uint16_t L = (uint16_t)(win_size - lag);
        float acc = 0;
        for (uint16_t i = 0; i < L; i++) {
            acc += signal[i] * signal[i + lag];
        }
        acf[lag] = acc / (float)L;
    }
}

/* ======================================================================
 *                   Stream Autocorrelation Function (ACF)
 * ======================================================================*/
/* helper: modular index in ring */
__attribute__((always_inline))
static inline uint32_t mod_i(uint32_t a, uint32_t m) {
    return (a < m) ? a : (a - m);
}

/* -------------------------------------------------------------------------
 * init: provide external buffers to avoid malloc on MCU
 * ring_buf: int16_t[N + K], acc_buf: int64_t[K]
 * -------------------------------------------------------------------------*/
void acf_stream_q15_init(acf_stream_q15_t *s,
                         uint16_t win_size, uint16_t max_lag,
                         int16_t *ring_buf,
                         int64_t *acc_buf)
{
    assert(s && ring_buf && acc_buf);
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);
    s->N    = win_size;
    s->K    = max_lag;
    s->size = (uint32_t)win_size + (uint32_t)max_lag;
    s->idx  = 0;
    s->seen = 0;
    s->ring = ring_buf;
    s->acc  = acc_buf;

    /* clear state */
    for (uint32_t i = 0; i < s->size; i++) s->ring[i] = 0;
    for (uint16_t k = 0; k < s->K; k++)    s->acc[k]  = 0;
}

/* -------------------------------------------------------------------------
 * init: provide external buffers to avoid malloc on MCU
 * ring_buf: int16_t[N + K], acc_buf: int64_t[K]
 * -------------------------------------------------------------------------*/
void acf_stream_q31_init(acf_stream_q31_t *s,
                         uint16_t win_size, uint16_t max_lag,
                         int32_t *ring_buf,
                         int64_t *acc_buf)
{
    assert(s && ring_buf && acc_buf);
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);
    s->N    = win_size;
    s->K    = max_lag;
    s->size = (uint32_t)win_size + (uint32_t)max_lag;
    s->idx  = 0;
    s->seen = 0;
    s->ring = ring_buf;
    s->acc  = acc_buf;

    /* clear state */
    for (uint32_t i = 0; i < s->size; i++) s->ring[i] = 0;
    for (uint16_t k = 0; k < s->K; k++)    s->acc[k]  = 0;
}

/* -------------------------------------------------------------------------
 * init: provide external buffers to avoid malloc on MCU
 * ring_buf: int16_t[N + K], acc_buf: int64_t[K]
 * -------------------------------------------------------------------------*/
void acf_stream_f32_init(acf_stream_f32_t *s,
                         uint16_t win_size, uint16_t max_lag,
                         float *ring_buf,
                         double *acc_buf)
{
    assert(s && ring_buf && acc_buf);
    assert(win_size >= 2 * max_lag && win_size >= ACF_MIN_WIN);
    s->N    = win_size;
    s->K    = max_lag;
    s->size = (uint32_t)win_size + (uint32_t)max_lag;
    s->idx  = 0;
    s->seen = 0;
    s->ring = ring_buf;
    s->acc  = acc_buf;

    for (uint32_t i = 0; i < s->size; i++) s->ring[i] = 0.0f;
    for (uint16_t k = 0; k < s->K;    k++) s->acc[k]  = 0.0;
}

/* -------------------------------------------------------------------------
 * push one sample, update accumulators
 * Formula (window [t-N+1..t]):
 * R_k(t) = R_k(t-1) + x_t * x_{t-k} - x_{t-N} * x_{t-N-k}
 * Add term valid when seen >= k+1; subtract when seen >= N+k+1.
 * -------------------------------------------------------------------------*/
void acf_stream_q15_push(acf_stream_q15_t *s, int16_t inp)
{
    /* write new sample at current index */
    s->ring[s->idx] = inp;

    /* increment seen first */
    s->seen++;

    /* update per-lag accumulators */
    for (uint16_t k = 0; k < s->K; k++) {
        /* add term if we have at least k-delayed sample: x_t * x_{t-k} */
        if (s->seen >= (uint32_t)k + 1U) {
            uint32_t i_del = mod_i(s->idx + s->size - (uint32_t)k, s->size);
            int16_t  x_del = s->ring[i_del];
            s->acc[k] += (int64_t)inp * (int64_t)x_del;
        }

        /* subtract term if window is full for this lag: x_{t-N} * x_{t-N-k} */
        if (s->seen >= (uint32_t)s->N + (uint32_t)k + 1U) {
            uint32_t i_old     = mod_i(s->idx + s->size - (uint32_t)s->N, s->size);
            uint32_t i_old_del = mod_i(s->idx + s->size - (uint32_t)s->N - (uint32_t)k, s->size);
            s->acc[k] -= (int64_t)s->ring[i_old] * (int64_t)s->ring[i_old_del];
        }
    }

    /* advance ring index */
    s->idx = (s->idx + 1U == s->size) ? 0U : (s->idx + 1U);
}

/* -------------------------------------------------------------------------
 * push one sample, update accumulators
 * Formula (window [t-N+1..t]):
 * R_k(t) = R_k(t-1) + x_t * x_{t-k} - x_{t-N} * x_{t-N-k}
 * Add term valid when seen >= k+1; subtract when seen >= N+k+1.
 * -------------------------------------------------------------------------*/
void acf_stream_q31_push(acf_stream_q31_t *s, int32_t inp)
{
    /* write new sample at current index */
    s->ring[s->idx] = inp;

    /* increment seen first */
    s->seen++;

    /* update per-lag accumulators */
    for (uint16_t k = 0; k < s->K; k++) {
        /* add term if we have at least k-delayed sample: x_t * x_{t-k} */
        if (s->seen >= (uint32_t)k + 1U) {
            uint32_t i_del = mod_i(s->idx + s->size - (uint32_t)k, s->size);
            int32_t  x_del = s->ring[i_del];
            s->acc[k] += (int64_t)inp * (int64_t)x_del;
        }

        /* subtract term if window is full for this lag: x_{t-N} * x_{t-N-k} */
        if (s->seen >= (uint32_t)s->N + (uint32_t)k + 1U) {
            uint32_t i_old     = mod_i(s->idx + s->size - (uint32_t)s->N, s->size);
            uint32_t i_old_del = mod_i(s->idx + s->size - (uint32_t)s->N - (uint32_t)k, s->size);
            s->acc[k] -= (int64_t)s->ring[i_old] * (int64_t)s->ring[i_old_del];
        }
    }

    /* advance ring index */
    s->idx = (s->idx + 1U == s->size) ? 0U : (s->idx + 1U);
}

/* -------------------------------------------------------------------------
 * push one sample, update accumulators
 * Formula (window [t-N+1..t]):
 * R_k(t) = R_k(t-1) + x_t * x_{t-k} - x_{t-N} * x_{t-N-k}
 * Add term valid when seen >= k+1; subtract when seen >= N+k+1.
 * -------------------------------------------------------------------------*/
void acf_stream_f32_push(acf_stream_f32_t *s, float inp)
{
    s->ring[s->idx] = inp;
    s->seen++;

    for (uint16_t k = 0; k < s->K; k++) {
        if (s->seen >= (uint32_t)k + 1U) {
            uint32_t i_del = mod_i(s->idx + s->size - (uint32_t)k, s->size);
            s->acc[k] += (double)inp * (double)s->ring[i_del];
        }
        if (s->seen >= (uint32_t)s->N + (uint32_t)k + 1U) {
            uint32_t i_old     = mod_i(s->idx + s->size - (uint32_t)s->N, s->size);
            uint32_t i_old_del = mod_i(s->idx + s->size - (uint32_t)s->N - (uint32_t)k, s->size);
            s->acc[k] -= (double)s->ring[i_old] * (double)s->ring[i_old_del];
        }
    }

    s->idx = (s->idx + 1U == s->size) ? 0U : (s->idx + 1U);
}

/* -------------------------------------------------------------------------
 * @brief Unbiased readout of streaming ACF (Q15). out_acf[K], r[0..K-1] = R_k/(N-k),
 *        where eff_win=min(seen,N). If eff_win<=k → 0.
 * eff_win = min(seen, N); for unbiased: divide by (eff_win - k).
 * If denominator <= 0 (warm-up) -> 0.
 * -------------------------------------------------------------------------*/
void acf_unbiased_stream_q15_get(const acf_stream_q15_t *s, int32_t *out_acf)
{
    /* effective window length: min(seen, N) */
    uint32_t eff_win = (s->seen < s->N) ? s->seen : s->N;

    for (uint16_t k = 0; k < s->K; k++) {
        int32_t y = 0;
        if (eff_win > (uint32_t)k) {
            uint32_t denom = eff_win - (uint32_t)k;
            int64_t v = s->acc[k] / denom;
            /* replace with your saturation macro if needed */
            y = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        }
        out_acf[k] = y;
    }
}

/* -------------------------------------------------------------------------
 * @brief Unbiased readout of streaming ACF (Q31). out_acf[K], r[0..K-1] = R_k/(N-k),
 *        where eff_win=min(seen,N). If eff_win<=k → 0.
 * eff_win = min(seen, N); for unbiased: divide by (eff_win - k).
 * If denominator <= 0 (warm-up) -> 0.
 * -------------------------------------------------------------------------*/
void acf_unbiased_stream_q31_get(const acf_stream_q31_t *s, int32_t *out_acf)
{
    uint32_t eff_win = (s->seen < s->N) ? s->seen : s->N;

    for (uint16_t k = 0; k < s->K; k++) {
        int32_t y = 0;
        if (eff_win > (uint32_t)k) {
            uint32_t denom = eff_win - (uint32_t)k;
            /* Q31 stays Q31 after division */
            int64_t v = s->acc[k] / (int64_t)denom;
            /* replace with your saturation macro if needed */
            y = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        }
        out_acf[k] = y;
    }
}

/* -------------------------------------------------------------------------
 * @brief Unbiased readout of streaming ACF (F32). out_acf[K], r[0..K-1] = R_k/(N-k),
 *        where eff_win=min(seen,N). If eff_win<=k → 0.
 * eff_win = min(seen, N); for unbiased: divide by (eff_win - k).
 * If denominator <= 0 (warm-up) -> 0.
 * -------------------------------------------------------------------------*/
void acf_unbiased_stream_f32_get(const acf_stream_f32_t *s, float *out_acf)
{
    uint32_t eff_win = (s->seen < s->N) ? s->seen : s->N;

    for (uint16_t k = 0; k < s->K; k++) {
        float y = 0.0f;
        if (eff_win > (uint32_t)k) {
            uint32_t denom = eff_win - (uint32_t)k;
            double v = s->acc[k] / (double)denom;
            y = (float)v;
        }
        out_acf[k] = y;
    }
}

/* -------------------------------------------------------------------------
 * read out ACF into int32, biased.
 * eff_win = min(seen, N); for unbiased: divide by (eff_win - k).
 * If denominator <= 0 (warm-up) -> 0.
 * -------------------------------------------------------------------------*/
void acf_biased_stream_q15_get(const acf_stream_q15_t *s, int32_t *out_acf)
{
    /* effective window length: min(seen, N) */
    uint32_t eff_win = (s->seen < s->N) ? s->seen : s->N;

    for (uint16_t k = 0; k < s->K; k++) {
        int32_t y = 0;
        if (eff_win > (uint32_t)k) {
            uint32_t denom = eff_win;
            int64_t v = s->acc[k] / denom;
            /* replace with your saturation macro if needed */
            y = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        }
        out_acf[k] = y;
    }
}

/* -------------------------------------------------------------------------
 * read out ACF into int32, biased.
 * eff_win = min(seen, N); for unbiased: divide by (eff_win - k).
 * If denominator <= 0 (warm-up) -> 0.
 * -------------------------------------------------------------------------*/
void acf_biased_stream_q31_get(const acf_stream_q31_t *s, int32_t *out_acf)
{
    uint32_t eff_win = (s->seen < s->N) ? s->seen : s->N;

    for (uint16_t k = 0; k < s->K; k++) {
        int32_t y = 0;
        if (eff_win > (uint32_t)k) {
            int64_t v = s->acc[k] / (int64_t)eff_win;
            y = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        }
        out_acf[k] = y;
    }
}

/* -------------------------------------------------------------------------
 * read out ACF into float, biased.
 * eff_win = min(seen, N); for unbiased: divide by (eff_win - k).
 * If denominator <= 0 (warm-up) -> 0.
 * -------------------------------------------------------------------------*/
void acf_biased_stream_f32_get(const acf_stream_f32_t *s, float *out_acf)
{
    uint32_t eff_win = (s->seen < s->N) ? s->seen : s->N;

    for (uint16_t k = 0; k < s->K; k++) {
        float y = 0.0f;
        if (eff_win > (uint32_t)k) {
            double v = s->acc[k] / (double)eff_win;
            out_acf[k] = (float)v;
        } else {
            out_acf[k] = 0.0f;
        }
    }
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF initialization (Q15). Snapshot window, no copies. Unbiased result.
 * @param win     Input window pointer [N].
 * @param acf_out Output ACF buffer [K].
 * @param N       Size of the input window.
 * @param K       Size of the ACF output buffer.
 * -------------------------------------------------------------------------*/
void acf_lazy_q15_init(acf_lazy_q15_t *s,
                       int16_t *win, uint16_t N,
                       int32_t *acf_out, uint16_t K)
{
    assert(s && win && acf_out);
    assert(N >= K && N >= ACF_MIN_WIN);

    s->win  = win;
    s->acf  = acf_out;
    s->N    = N;
    s->K    = K;
    s->k    = 0;
    s->i    = 0;
    s->acc  = 0;
    s->busy = 0;
    s->done = 0;
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF start (Q15). Snapshot window, no copies. Unbiased result.
 * @note  Call acf_lazy_q15_step() repeatedly until s->done==1.
 * -------------------------------------------------------------------------*/
void acf_lazy_q15_start(acf_lazy_q15_t *s)
{
    s->cor   = 0;
    s->k     = 0;
    s->i     = 0;
    s->acc   = 0;
    s->busy  = 1;
    s->done  = 0;
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF initialization (Q31). Snapshot window, no copies. Unbiased result.
 * @param win     Input window pointer [N].
 * @param acf_out Output ACF buffer [K].
 * @param N       Size of the input window.
 * @param K       Size of the ACF output buffer.
 * -------------------------------------------------------------------------*/
void acf_lazy_q31_init(acf_lazy_q31_t *s,
                       int32_t *win, uint16_t N,
                       int32_t *acf_out, uint16_t K)
{
    assert(s && win && acf_out);
    assert(N >= K && N >= ACF_MIN_WIN);

    s->win  = win;
    s->acf  = acf_out;
    s->N    = N;
    s->K    = K;
    s->k    = 0;
    s->i    = 0;
    s->acc  = 0;
    s->busy = 0;
    s->done = 0;
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF start (Q31). Snapshot window, no copies. Unbiased result.
 * @note  Call acf_lazy_q31_step() repeatedly until s->done==1.
 * -------------------------------------------------------------------------*/
void acf_lazy_q31_start(acf_lazy_q31_t *s)
{
    s->cor   = 0;
    s->k     = 0;
    s->i     = 0;
    s->acc   = 0;
    s->busy  = 1;
    s->done  = 0;
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF initialization (F32). Snapshot window, no copies. Unbiased result.
 * @param win     Input window pointer [N].
 * @param acf_out Output ACF buffer [K].
 * @param N       Size of the input window.
 * @param K       Size of the ACF output buffer.
 * -------------------------------------------------------------------------*/
void acf_lazy_f32_init(acf_lazy_f32_t *s,
                       float *win, uint16_t N,
                       float *acf_out, uint16_t K)
{
    assert(s && win && acf_out);
    assert(N >= K && N >= ACF_MIN_WIN);

    s->win  = win;
    s->acf  = acf_out;
    s->N    = N;
    s->K    = K;
    s->k    = 0;
    s->i    = 0;
    s->acc  = 0;
    s->busy = 1;
    s->done = 0;
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF start (F32). Snapshot window, no copies. Unbiased result.
 * @note  Call acf_lazy_f32_step() repeatedly until s->done==1.
 * -------------------------------------------------------------------------*/
void acf_lazy_f32_start(acf_lazy_f32_t *s)
{
    s->cor   = 0;
    s->k     = 0;
    s->i     = 0;
    s->acc   = 0;
    s->busy  = 1;
    s->done  = 0;
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF step(Q15).Advances up to budget_mul MACs.
 * -------------------------------------------------------------------------*/
void acf_lazy_q15_step(acf_lazy_q15_t *s, uint16_t budget_mul)
{
    assert(budget_mul > 0);
    if (!s->busy) return;

    while (budget_mul) {
        if (s->k >= s->K) { s->busy = 0; s->done = 1; return; }

        uint16_t L = (uint16_t)(s->N - s->k);
        if (s->i < L) {
            s->acc += (int64_t)s->win[s->i] * (int64_t)s->win[s->i + s->k];
            s->i++;
            budget_mul--;
            continue;
        }

        /* finalize current lag */
        int64_t v = s->acc / (int64_t)L;
        s->cor = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        s->acf[s->k] = s->cor;
        s->k++;
        s->i   = 0;
        s->acc = 0;
    }
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF step(Q31).Advances up to budget_mul MACs.
 * -------------------------------------------------------------------------*/
void acf_lazy_q31_step(acf_lazy_q31_t *s, uint16_t budget_mul)
{
    assert(budget_mul > 0);
    if (!s->busy) return;

    while (budget_mul) {
        if (s->k >= s->K) { s->busy = 0; s->done = 1; return; }

        uint16_t L = (uint16_t)(s->N - s->k);
        if (s->i < L) {
            s->acc += (int64_t)s->win[s->i] * (int64_t)s->win[s->i + s->k];
            s->i++;
            budget_mul--;
            continue;
        }

        /* finalize current lag */
        int64_t v = s->acc / (int64_t)L;
        s->cor = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
        s->acf[s->k] = s->cor;
        s->k++;
        s->i = 0;
        s->acc = 0;
    }
}

/* -------------------------------------------------------------------------
 * @brief Lazy ACF step(F32).Advances up to budget_mul MACs.
 * -------------------------------------------------------------------------*/
void acf_lazy_f32_step(acf_lazy_f32_t *s, uint16_t budget_mul)
{
    assert(budget_mul > 0);
    if (!s->busy) return;

    while (budget_mul) {
        if (s->k >= s->K) { s->busy = 0; s->done = 1; return; }

        uint16_t L = (uint16_t)(s->N - s->k);
        if (s->i < L) {
            s->acc += (double)s->win[s->i] * (double)s->win[s->i + s->k];
            s->i++;
            budget_mul--;
            continue;
        }

        /* finalize current lag */
        s->cor = (float)(s->acc / (double)L);
        s->acf[s->k] = s->cor;
        s->k++;
        s->i = 0;
        s->acc = 0;
    }
}

/* fast wrap: for a < 2*m return a % m using single subtract */
__attribute__((always_inline))
static inline uint16_t wrap_u16(uint16_t a, uint16_t m) {
    return (a >= m) ? (uint16_t)(a - m) : a;
}

/**
 * @brief Updates the correlator with a new sample and calculates the ACF value
 *        for the next sequential lag.
 *
 * @param s    [in,out] Pointer to the iwa_q15_t state structure, which holds
 *             the current state of the correlator and will be updated by this function.
 *             Must be created with IWA_CONSTRUCTOR()
 * @param inp  [in]     The new Q15 input sample to be processed.
 * @return     The calculated unbiased ACF value for the current lag.
 *             Returns 0 during the initial buffer fill phase.
 */
int32_t iwa_update_q15(iwa_q15_t * restrict s, int16_t inp)
{
    /* Basic invariants */
    assert(s->win_buf != NULL);

    /* Write the new sample into the ring buffer */
    s->win_buf[s->write_idx++] = inp;
    if (s->write_idx >= s->N)
        s->write_idx = 0;

    /* Perform a brute-force calculation for this single lag over the entire window. */
    uint16_t L = s->N - s->current_lag;
    int64_t  acc = 0;

    /* The oldest sample in the window is at the current write_idx */
    for (uint16_t i = 0, j = s->write_idx, k = s->write_idx + s->current_lag; i < L; i++, j++, k++) {
        uint16_t idx1 = (j >= s->N) ? j - s->N : j;
        uint16_t idx2 = (k >= s->N) ? k - s->N : k;
        acc += (int64_t)s->win_buf[idx1] * (int64_t)s->win_buf[idx2];
    }

    /* Next lag for the next function call. */
    if (++s->current_lag >= s->max_lag) {
        s->current_lag = 0; // Wrap around to the first lag.
    }

    /* The result is the unbiased estimate for the current lag. */
    int64_t v = acc / (int64_t)L;
    return (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
}

/**
 * @brief Updates the correlator with a new sample and calculates the ACF value
 *        for the next sequential lag.
 *
 * @param s    [in,out] Pointer to the iwa_q31_t state structure, which holds
 *             the current state of the correlator and will be updated by this function.
 *             Must be created with IWA_CONSTRUCTOR()
 * @param inp  [in]     The new Q31 input sample to be processed.
 * @return     The calculated unbiased ACF value for the current lag.
 *             Returns 0 during the initial buffer fill phase.
 */
int32_t iwa_update_q31(iwa_q31_t *s, int32_t inp)
{
    /* Basic invariants */
    assert(s->win_buf != NULL);

    /* Write the new sample into the ring buffer */
    s->win_buf[s->write_idx++] = inp;
    if (s->write_idx >= s->N)
        s->write_idx = 0;

    /* Perform a brute-force calculation for this single lag over the entire window. */
    uint16_t L = s->N - s->current_lag;
    int64_t acc = 0;

    /* The oldest sample in the window is at the current write_idx */
    for (uint16_t i = 0, j = s->write_idx, k = s->write_idx + s->current_lag; i < L; i++, j++, k++) {
        uint16_t idx1 = (j >= s->N) ? j - s->N : j;
        uint16_t idx2 = (k >= s->N) ? k - s->N : k;
        acc += (int64_t)s->win_buf[idx1] * (int64_t)s->win_buf[idx2];
    }

    /* Next lag for the next function call. */
    if (++s->current_lag >= s->max_lag) {
        s->current_lag = 0; // Wrap around to the first lag.
    }

    /* The result is the unbiased estimate for the current lag. */
    int64_t v = acc / (int64_t)L;
    return (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
}

/**
 * @brief Updates the correlator with a new sample and calculates the ACF value
 *        for the next sequential lag.
 *
 * @param s    [in,out] Pointer to the iwa_f32_t state structure, which holds
 *             the current state of the correlator and will be updated by this function.
 *             Must be created with IWA_CONSTRUCTOR()
 * @param inp  [in]     The new F32 input sample to be processed.
 * @return     The calculated unbiased ACF value for the current lag.
 *             Returns 0 during the initial buffer fill phase.
 */
float iwa_update_f32(iwa_f32_t *s, float inp)
{
    /* Basic invariants */
    assert(s->win_buf != NULL);

    /* Write the new sample into the ring buffer */
    s->win_buf[s->write_idx++] = inp;
    if (s->write_idx >= s->N)
        s->write_idx = 0;

    /* Perform a brute-force calculation for this single lag over the entire window. */
    uint16_t L = s->N - s->current_lag;
    double acc = 0;

    /* The oldest sample in the window is at the current write_idx */
    for (uint16_t i = 0, j = s->write_idx, k = s->write_idx + s->current_lag; i < L; i++, j++, k++) {
        uint16_t idx1 = (j >= s->N) ? j - s->N : j;
        uint16_t idx2 = (k >= s->N) ? k - s->N : k;
        acc += (double)s->win_buf[idx1] * (double)s->win_buf[idx2];
    }

    /* Next lag for the next function call. */
    if (++s->current_lag >= s->max_lag) {
        s->current_lag = 0; // Wrap around to the first lag.
    }

    /* The result is the unbiased estimate for the current lag. */
    return (float)(acc / L);
}

/**
 * @brief Update with one new sample and compute next ACF lag (unbiased) over frozen half-window.
 * @details Ping-pong halves: write into pWrite[N/2]; when filled, swap halves, reset cur_lag=0,
 *          set seq=0 and immediately allow computing one full-lag per call.
 *          Work per call: O(win/2 - cur_lag) MACs (one lag). Average ≈ (win/2 - max_lag/2).
 * @param s   [in,out] stacf_q15_t state. Must be created with STCAF_CONSTRUCTOR()
 * @param inp [in]     New Q15 sample.
 * @return     Last computed unbiased ACF value (or previous if this call didn't compute).
 */
int32_t stacf_update_q15(stacf_q15_t *s, int16_t inp)
{
    /* Basic invariants */
    assert(s->pWrite != NULL && s->pRead != NULL && s->pp_buf != NULL);

    /* write new sample into live half */
    s->pWrite[s->write_idx++] = inp;
    s->dc_acc += inp;

    /* if live half is full -> rotate halves, reset lag scan, arm compute */
    if (s->write_idx >= (s->N >> 1)) {
        s->write_idx = 0;
        s->cur_lag   = 0;
        s->seq       = 0; /* enable compute on this and subsequent calls */
        s->dc        = s->dc_acc / ((s->N >> 1));
        s->dc_acc    = 0;
        /* swap read/write halves (freeze snapshot) */
        int16_t *tmp = s->pRead;
        s->pRead     = s->pWrite;
        s->pWrite    = tmp;
    }

    /* compute exactly one lag if armed and lag budget not exhausted */
    if (s->seq == 0) {
        uint16_t win = (uint16_t)(s->N >> 1);       /* snapshot length */
        uint16_t L   = (uint16_t)(win - s->cur_lag);/* unbiased length */
        int64_t  acc = 0;

        /* sum_{i=0}^{L-1} pRead[i] * pRead[i + cur_lag] */
        for (uint16_t i = 0; i < L; i++) {
            int64_t s1 = s->pRead[i];
            int64_t s2 = s->pRead[i + s->cur_lag];
            acc += (s1 - s->dc) * (s2 - s->dc);
        }

        s->cur_lag++; /* next lag next time */

        /* divide by L (unbiased). Replace with your SAT macro if desired. */
        int64_t v = acc / (int64_t)L;
        s->result = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
    }
    s->seq ^= 1; /* 0->1 skip next call; 1->0 allow next call */
    return s->result;
}

/**
 * @brief Update with one new sample and compute next ACF lag (unbiased) over frozen half-window (Q31).
 * @details Ping-pong halves: write into pWrite[N/2]; when filled, swap halves, reset cur_lag=0,
 *          set seq=0 and immediately allow computing one full-lag per call.
 *          Work per call: O(win/2 - cur_lag) MACs (one lag). Average ≈ (win/2 - max_lag/2).
 * @param s   [in,out] stacf_q31_t state.  Must be created with STCAF_CONSTRUCTOR()
 * @param inp [in]     New Q31 sample.
 * @return    Last computed unbiased ACF value (Q31) for the current lag (or previous if no compute this call).
 */
int32_t stacf_update_q31(stacf_q31_t *s, int32_t inp)
{
    /* Basic invariants */
    assert(s->pWrite && s->pRead && s->pp_buf);
    assert(s->N > ACF_MIN_WIN << 1 && s->max_lag == s->N >> 2);

    /* write new sample into live half */
    s->pWrite[s->write_idx++] = inp;
    s->dc_acc += inp;

    /* if live half is full -> rotate halves, reset lag scan, arm compute */
    if (s->write_idx >= (s->N >> 1)) {
        s->write_idx = 0;
        s->cur_lag   = 0;
        s->seq       = 0; /* enable compute on this and subsequent calls */
        s->dc        = s->dc_acc / ((s->N >> 1));
        s->dc_acc    = 0;
        /* swap read/write halves (freeze snapshot) */
        int32_t *tmp = s->pRead;
        s->pRead     = s->pWrite;
        s->pWrite    = tmp;
    }

    /* compute exactly one lag if armed and lag budget not exhausted */
    if (s->seq == 0) {
        uint16_t win = (uint16_t)(s->N >> 1);       /* snapshot length */
        uint16_t L   = (uint16_t)(win - s->cur_lag);/* unbiased length */
        int64_t  acc = 0;

        /* acc += ((x[i]*x[i+lag]) >> 31) to keep Q31 scale and avoid int64 overflow */
        for (uint16_t i = 0; i < L; i++) {
            int64_t s1 = s->pRead[i];
            int64_t s2 = s->pRead[i + s->cur_lag];
            acc += (s1 - s->dc) * (s2 - s->dc);
        }

        s->cur_lag++; /* next lag next time */

        /* divide by L (unbiased). Replace with your saturation macro if desired. */
        int64_t v = acc / (int64_t)L; /* Q31 */
        s->result = (v > INT32_MAX) ? INT32_MAX : (v < INT32_MIN) ? INT32_MIN : (int32_t)v;
    }
    s->seq ^= 1; /* 0->1 skip next call; 1->0 allow next call */
    return s->result;
}

/**
 * @brief Update with one new sample and compute next ACF lag (unbiased) over frozen half-window.
 * @details Ping-pong halves: write into pWrite[N/2]; when filled, swap halves, reset cur_lag=0,
 *          set seq=0 and immediately allow computing one full-lag per call.
 *          Work per call: O(win/2 - cur_lag) MACs (one lag). Average ≈ (win/2 - max_lag/2).
 * @param s   [in,out] stacf_f32_t state. Must be created with STCAF_CONSTRUCTOR()
 * @param inp [in]     New F32 sample.
 * @return    Last computed unbiased ACF value (or previous if this call didn't compute).
 */
float stacf_update_f32(stacf_f32_t *s, float inp)
{
    /* Basic invariants */
    assert(s->pWrite && s->pRead && s->pp_buf);
    assert(s->N > ACF_MIN_WIN << 1 && s->max_lag == s->N >> 2);

    /* write new sample into live half */
    s->pWrite[s->write_idx++] = inp;
    s->dc_acc += inp;

    /* if live half is full -> rotate halves, reset lag scan, arm compute */
    if (s->write_idx >= (s->N >> 1)) {
        s->write_idx = 0;
        s->cur_lag   = 0;
        s->seq       = 0; /* enable compute on this and subsequent calls */
        s->dc        = s->dc_acc / ((s->N >> 1));
        s->dc_acc    = 0;
        /* swap read/write halves (freeze snapshot) */
        float *tmp   = s->pRead;
        s->pRead     = s->pWrite;
        s->pWrite    = tmp;
    }

    /* compute exactly one lag if armed and lag budget not exhausted */
    if (s->seq == 0) {
        uint16_t win = (uint16_t)(s->N >> 1); /* snapshot length */
        uint16_t L   = (uint16_t)(win - s->cur_lag);/* unbiased length */
        double   acc = 0;

        /* sum_{i=0}^{L-1} pRead[i] * pRead[i + cur_lag] */
        for (uint16_t i = 0; i < L; i++) {
            double s1 = s->pRead[i];
            double s2 = s->pRead[i + s->cur_lag];
            acc += (s1 - s->dc) * (s2 - s->dc);
        }

        s->cur_lag++; /* next lag next time */

        /* divide by L (unbiased). Replace with your SAT macro if desired. */
        s->result = (float)(acc / (double)L);
    }
    s->seq ^= 1; /* 0->1 skip next call; 1->0 allow next call */
    return s->result;
}

/* ======================================================================
 * Savitzky–Golay smoothing (streaming, symmetric FIR), Q15/Q31/F32
 * Window length: W (odd), half-length M = (W-1)/2
 * Coefficients: symmetric, provided as half-vector c[0..M]
 *   Full-sum constraint:
 *     Q15/Q31: c[0] + 2*sum_{i=1..M} c[i] == 1.0 (in the respective Q)
 *     F32:     c[0] + 2*sum_{i=1..M} c[i] == 1.0f
 * Output latency: (W-1)/2 samples (linear phase)
 * ======================================================================*/

/** @brief Savitzky–Golay smoothing (streaming, symmetric FIR)
 *  @param [in] s      sg_q15_t structure generated with SG_CONSTRUCTOR()
 *  @param [in] x_new  current value to push
 *  @param [in] y_out  pointer to filtered result
 */
void  sg_q15_push(sg_q15_t *s, int16_t x_new, int16_t *y_out)
{
    s->ring[s->idx] = x_new;
    s->idx = (s->idx + 1u == s->W) ? 0u : (s->idx + 1u);
    /* center sample is M behind the current write position */
    uint32_t center = s->idx + s->W - s->M;
    center = (center >= s->W) ? (center - s->W) : center;

    int64_t acc = (int64_t)s->c[0] * (int64_t)s->ring[center]; /* Q15*Q15 = Q30 */

    for (uint16_t i = 1; i <= s->M; i++) {
        uint16_t il = center + s->W - i;
        uint16_t ir = center + i;
        if (il >= s->W) il = (il - s->W);
        if (ir >= s->W) ir = (ir - s->W);
        /* two safe MACs instead of (xL + xR) * c[i] */
        acc += (int64_t)s->c[i] * (int64_t)s->ring[il];
        acc += (int64_t)s->c[i] * (int64_t)s->ring[ir];
    }

    /* back to Q15 with symmetric rounding */
    acc += (acc >= 0) ? (1LL << 14) : -(1LL << 14);
    int32_t y = (int32_t)(acc >> 15);
    *y_out = (y > INT16_MAX) ? INT16_MAX : (y < INT16_MIN) ? INT16_MIN : (int16_t)y;
}

/** @brief Savitzky–Golay smoothing (streaming, symmetric FIR)
 *  @param [in] s      sg_q15_t structure generated with SG_CONSTRUCTOR()
 *  @param [in] x_new  current value to push
 *  @param [in] y_out  pointer to filtered result
 */
void sg_q31_push(sg_q31_t *s, int32_t x_new, int32_t *y_out)
{
    s->ring[s->idx] = x_new;
    s->idx = (s->idx + 1u == s->W) ? 0u : (s->idx + 1u);

    uint32_t center = s->idx + s->W - s->M;
    center = (center >= s->W) ? (center - s->W) : center;

    /* accumulate in Q31 by reducing each product to Q31 first */
    int64_t acc = 0; /* Q31 */
    int64_t p = (int64_t)s->c[0] * (int64_t)s->ring[center]; /* Q62 */
    /* symmetric rounding to Q31 */
    p = (p >= 0) ? (p + (1LL << 30)) : (p - (1LL << 30));
    acc += (p >> 31);

    for (uint16_t i = 1; i <= s->M; i++) {
        uint16_t il = center + s->W - i;
        uint16_t ir = center + i;
        if (il >= s->W) il = (il - s->W);
        if (ir >= s->W) ir = (ir - s->W);

        int64_t pL = (int64_t)s->c[i] * (int64_t)s->ring[il];
        pL = (pL >= 0) ? (pL + (1LL << 30)) : (pL - (1LL << 30));
        acc += (pL >> 31);

        int64_t pR = (int64_t)s->c[i] * (int64_t)s->ring[ir];
        pR = (pR >= 0) ? (pR + (1LL << 30)) : (pR - (1LL << 30));
        acc += (pR >> 31);
    }

    /* acc already Q31 */
    /* optional saturation macro here */
    *y_out = (acc > INT32_MAX) ? INT32_MAX : (acc < INT32_MIN) ? INT32_MIN : (int32_t)acc;
}

/** @brief Savitzky–Golay smoothing (streaming, symmetric FIR)
 *  @param [in] s      sg_q15_t structure generated with SG_CONSTRUCTOR()
 *  @param [in] x_new  current value to push
 *  @param [in] y_out  pointer to filtered result
 */
void sg_f32_push(sg_f32_t *s, float x_new, float *y_out)
{
    s->ring[s->idx] = x_new;
    s->idx = (s->idx + 1u == s->W) ? 0u : (s->idx + 1u);

    uint32_t center = s->idx + s->W - s->M;
    center = (center >= s->W) ? (center - s->W) : center;

    double acc = (double)s->c[0] * (double)s->ring[center];

    for (uint16_t i = 1; i <= s->M; i++) {
        uint16_t il = center + s->W - i;
        uint16_t ir = center + i;
        if (il >= s->W) il = (il - s->W);
        if (ir >= s->W) ir = (ir - s->W);
        acc += (double)s->c[i] * (double)s->ring[il];
        acc += (double)s->c[i] * (double)s->ring[ir];
    }

    *y_out = (float)acc;
}

/** @brief Savitzky–Golay smoothing (streaming, symmetric FIR) coefficients */
/* ===== W=3 (M=1), d=2 ===== */
const float   sg_f32_W3_c2[2] = {1.0f, 0.0f};
const int16_t sg_q15_W3_c2[2] = {32767, 0};
const int32_t sg_q31_W3_c2[2] = {2147483647, 0};
/* ===== W=5 (M=2), d=2 ===== */
const float   sg_f32_W5_c3[3] = {0.485714285714f, 0.342857142857f, -0.085714285714f};
const int16_t sg_q15_W5_c3[3] = {15917, 11234, -2809};
const int32_t sg_q31_W5_c3[3] = {1043063485, 736280108, -184070027};
/* ===== W=7 (M=3), d=2 ===== */
const float   sg_f32_W7_c4[4] = {0.333333333333f, 0.285714285714f, 0.142857142857f, -0.095238095238f};
const int16_t sg_q15_W7_c4[4] = {10923, 9362, 4681, -3121};
const int32_t sg_q31_W7_c4[4] = {715827883, 613566756, 306783378, -204522252};
/* ===== W=9 (M=4), d=2 ===== */
const float   sg_f32_W9_c5[5] = {0.255411255411f, 0.233766233766f, 0.168831168831f, 0.060606060606f, -0.090909090909f};
const int16_t sg_q15_W9_c5[5] = {8369, 7660, 5532, 1986, -2979};
const int32_t sg_q31_W9_c5[5] = {548491495, 502009164, 362562174, 130150524, -195225786};
/* ===== W=11 (M=5), d=2 =6==== */
const float   sg_f32_W11_c6[6] = {0.207459207459207f, 0.195804195804196f, 0.160839160839161f, 0.102564102564103f, 0.020979020979021f, -0.083916083916084f};
const int16_t sg_q15_W11_c6[6] = {6799, 6416, 5270, 3361, 687, -2750};
const int32_t sg_q31_W11_c6[6] = {445515255, 420486309, 345399468, 220254733, 45052104, -180208418};
/* ===== W=13 (M=6), d=2 ===== */
const float   sg_f32_W13_c7[7] = {0.174825174825175f, 0.167832167832168f, 0.146853146853147f, 0.111888111888112f, 0.062937062937063f, 0.000000000000000f, -0.076923076923077f};
const int16_t sg_q15_W13_c7[7] = {5731, 5499, 4812, 3666, 2062, 0, -2521};
const int32_t sg_q31_W13_c7[7] = {375434205, 360416836, 315364731, 240277891, 135156313, 0, -165191050};
/* ===== W=15 (M=7), d=2 ===== */
const float   sg_f32_W15_c8[8] = {0.151131221719457f, 0.146606334841629f, 0.133031674208145f, 0.110407239819005f, 0.078733031674208f, 0.038009049773756f, -0.011764705882353f, -0.070588235294118f};
const int16_t sg_q15_W15_c8[8] = {4951, 4804, 4359, 3618, 2580, 1245, -385, -2313};
const int32_t sg_q31_W15_c8[8] = {324551825, 314834707, 285683345, 237097742, 169077898, 81623813, -25264513, -151587081};
/* ===== W=17 (M=8), d=2 ===== */
const float   sg_f32_W17_c9[9] = {0.133126934984520f, 0.130030959752322f, 0.120743034055728f, 0.105263157894737f, 0.083591331269350f, 0.055727554179567f, 0.021671826625387f, -0.018575851393189f, -0.065015479876161f};
const int16_t sg_q15_W17_c9[9] = {4363, 4261, 3956, 3449, 2739, 1826, 710, -609, -2130};
const int32_t sg_q31_W17_c9[9] = {285887917, 279239360, 259293691, 226050910, 179511017, 119674011, 46539893, -39891337, -139619680};
/* ===== W=19 (M=9), d=2 ===== */
const float   sg_f32_W19_c10[10] = {0.118973905351614f, 0.116762494471473f, 0.110128261831048f, 0.099071207430341f, 0.083591331269350f, 0.063688633348076f, 0.039363113666519f, 0.010614772224679f, -0.022556390977444f, -0.060150375939850f};
const int16_t sg_q15_W19_c10[10] = {3897, 3826, 3609, 3246, 2739, 2087, 1290, 348, -739, -1971};
const int32_t sg_q31_W19_c10[10] = {255494515, 250745548, 236498641, 212753798, 179511017, 136770299, 84531643, 22795050, -48439481, -129171949};
/* ===== W=21 (M=10), d=2 ===== */
const float   sg_f32_W21_c11[11] = {0.107551487414188f, 0.105916966328866f, 0.101013403072900f, 0.092840797646290f, 0.081399150049036f, 0.066688460281138f, 0.048708728342596f, 0.027459954233410f, 0.002942137953580f, -0.024844720496894f, -0.055900621118012f};
const int16_t sg_q15_W21_c11[11] = {3525, 3471, 3310, 3042, 2667, 2185, 1596, 900, 96, -814, -1832};
const int32_t sg_q31_W21_c11[11] = {230965059, 227454953, 216924631, 199374095, 174803344, 143212378, 104601198, 58969803, 6318193, -53353631, -120045670};
/* ===== W=23 (M=11), d=2 ===== */
const float   sg_f32_W23_c12[12] = {0.098136645962733f, 0.096894409937888f, 0.093167701863354f, 0.086956521739130f, 0.078260869565217f, 0.067080745341615f, 0.053416149068323f, 0.037267080745342f, 0.018633540372671f, -0.002484472049689f, -0.026086956521739f, -0.052173913043478f};
const int16_t sg_q15_W23_c12[12] = {3217, 3175, 3053, 2849, 2564, 2198, 1750, 1221, 611, -81, -855, -1710};
const int32_t sg_q31_W23_c12[12] = {210746839, 208079161, 200076116, 186737709, 168063938, 144054804, 114710307, 80030447, 40015223, -5335363, -56021313, -112042625};
/* ===== W=25 (M=12), d=2 ===== */
const float   sg_f32_W25_c13[13] = {0.090241545893720f, 0.089275362318841f, 0.086376811594203f, 0.081545893719807f, 0.074782608695652f, 0.066086956521739f, 0.055458937198068f, 0.042898550724638f, 0.028405797101449f, 0.011980676328502f, -0.006376811594203f, -0.026666666666667f, -0.048888888888889f};
const int16_t sg_q15_W25_c13[13] = {2957, 2925, 2830, 2672, 2450, 2166, 1817, 1406, 931, 393, -209, -874, -1602};
const int32_t sg_q31_W25_c13[13] = {193792245, 191717381, 185492790, 175118473, 160594429, 141920658, 119097161, 92123936, 61000985, 25728307, -13694099, -57266231, -104988089};
/* ===== W=27 (M=13), d=2 ===== */
const float   sg_f32_W27_c14[14] = {0.083524904214559f, 0.082758620689655f, 0.080459770114943f, 0.076628352490421f, 0.071264367816092f, 0.064367816091954f, 0.055938697318008f, 0.045977011494253f, 0.034482758620690f, 0.021455938697318f, 0.006896551724138f, -0.009195402298851f, -0.026819923371648f, -0.045977011494253f};
const int16_t sg_q15_W27_c14[14] = {2735, 2712, 2637, 2511, 2335, 2109, 1833, 1507, 1130, 703, 226, -301, -879, -1507};
const int32_t sg_q31_W27_c14[14] = {179368361, 177722785, 172786041, 164558134, 153039065, 138228833, 120127438, 98734880, 74051160, 46076278, 14810232, -19746976, -57595347, -98734880};
/* ===== W=29 (M=14), d=2 ===== */
const float   sg_f32_W29_c15[15] = {0.077740699542702f, 0.077122728958102f, 0.075268817204301f, 0.072178964281300f, 0.067853170189099f, 0.062291434927697f, 0.055493758497096f, 0.047460140897293f, 0.038190582128291f, 0.027685082190088f, 0.015943641082684f, 0.002966258806081f, -0.011247064639723f, -0.026696329254728f, -0.043381535038932f};
const int16_t sg_q15_W29_c15[15] = {2555, 2527, 2466, 2365, 2223, 2041, 1818, 1555, 1251, 907, 522, 97, -369, -875, -1422};
const int32_t sg_q31_W29_c15[15] = {166946879, 165619799, 161638554, 155003146, 145713573, 133769838, 119171939, 101919877, 82013651, 59453261, 34238709, 6369992, -24152887, -57329931, -93161137};
