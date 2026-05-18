/*
 * delay.c
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */


#include "delay.h"

/* ======================================================================
 *       Implementation of the delay function using idle clocks
 *  The functions disable interrupts for delay time
 *
 *  @param ms  delay (ms)
 * ======================================================================*/
__attribute__((flatten, optimize("O0")))
void delay_ms(const uint32_t ms)
{
  __asm volatile (
        "MRS r0, primask \n\t"
        "cpsid i \n\t"
        ".syntax unified \n\t"
        "mov r3, %[loops] \n\t"
        "bne_loop_%=: \n\t"
        "subs r3, #1 \n\t"
        "bne bne_loop_%= \n\t"
        ".syntax divided \n\t"
        "MSR primask, r0"
        :: [loops] "r" (__LOOP_PER_MS(ms))
        : "r3", "r0", "cc", "memory"
    );
}

/* ======================================================================
 *       Implementation of the delay function using idle clocks
 *  The function disables interrupts for delay time
 *
 *  @param us  delay (us)
 * ======================================================================*/
__attribute__((flatten, optimize("O0")))
void delay_us(const uint32_t us)
{
  __asm volatile (
        "MRS r0, primask \n\t"
        "cpsid i \n\t"
        ".syntax unified \n\t"
        "mov r3, %[loops] \n\t"
        "bne_loop_%=: \n\t"
        "subs r3, #1 \n\t"
        "bne bne_loop_%= \n\t"
        ".syntax divided \n\t"
        "MSR primask, r0"
        :: [loops] "r" (__LOOP_PER_US(us))
        : "r3", "r0", "cc", "memory"
    );
}

/* ======================================================================
 *       Implementation of the delay function using idle clocks
 *  The function doesn't disable interrupts for delay time,
 *  thus delay might take more time, cause of interrupts handlers execution
 *
 *  @param ms  delay (ms)
 * ======================================================================*/
__attribute__((flatten, optimize("O0")))
void _delay_ms(const uint32_t ms)
{
  __asm volatile (
        ".syntax unified \n\t"
        "mov r3, %[loops] \n\t"
        "bne_loop_%=: \n\t"
        "subs r3, #1 \n\t"
        "bne bne_loop_%= \n\t"
        ".syntax divided \n\t"
        :: [loops] "r" (__LOOP_PER_MS(ms))
        : "r3", "cc"
    );
}

/* ======================================================================
 *       Implementation of the delay function using idle clocks
 *  The function doesn't disable interrupts for delay time,
 *  thus delay might take more time, cause of interrupts handlers execution
 *
 *  @param us  delay (us)
 * ======================================================================*/
__attribute__((flatten, optimize("O0")))
void _delay_us(const uint32_t us)
{
  __asm volatile (
        ".syntax unified \n\t"
        "mov r3, %[loops] \n\t"
        "bne_loop_%=: \n\t"
        "subs r3, #1 \n\t"
        "bne bne_loop_%= \n\t"
        ".syntax divided \n\t"
        :: [loops] "r" (__LOOP_PER_US(us))
        : "r3", "cc"
    );
}
