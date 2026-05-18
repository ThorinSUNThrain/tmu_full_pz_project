/*
 * delay.h
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */

#ifndef INC_DELAY_H_
#define INC_DELAY_H_
#include <stdint.h>
#include <stdbool.h>


#define __SYSCLK__               1000000ULL


#define __delay_cycles(a)    ___delay_cycles_ ## a

/* ================================================================
 *                          Private macros
 * ================================================================ */
#define __LOOP_PER_US(us)    (uint32_t)(((__SYSCLK__*us/1000000)/3)-3)
#define __LOOP_PER_MS(ms)    (uint32_t)(((__SYSCLK__*ms/1000)/3)-3)

#define ___delay_cycles_1    __ASM volatile ("nop")
#define ___delay_cycles_2    __ASM volatile ("nop");___delay_cycles_1
#define ___delay_cycles_3    __ASM volatile ("nop");___delay_cycles_2
#define ___delay_cycles_4    __ASM volatile ("nop");___delay_cycles_3
#define ___delay_cycles_5    __ASM volatile ("nop");___delay_cycles_4
#define ___delay_cycles_6    __ASM volatile ("nop");___delay_cycles_5
#define ___delay_cycles_7    __ASM volatile ("nop");___delay_cycles_6
#define ___delay_cycles_8    __ASM volatile ("nop");___delay_cycles_7
#define ___delay_cycles_9    __ASM volatile ("nop");___delay_cycles_8
#define ___delay_cycles_10   __ASM volatile ("nop");___delay_cycles_9
#define ___delay_cycles_11   __ASM volatile ("nop");___delay_cycles_10
#define ___delay_cycles_12   __ASM volatile ("nop");___delay_cycles_11
#define ___delay_cycles_13   __ASM volatile ("nop");___delay_cycles_12
#define ___delay_cycles_14   __ASM volatile ("nop");___delay_cycles_13
#define ___delay_cycles_15   __ASM volatile ("nop");___delay_cycles_14
#define ___delay_cycles_16   __ASM volatile ("nop");___delay_cycles_15
#define ___delay_cycles_17   __ASM volatile ("nop");___delay_cycles_16
#define ___delay_cycles_18   __ASM volatile ("nop");___delay_cycles_17
#define ___delay_cycles_19   __ASM volatile ("nop");___delay_cycles_18
#define ___delay_cycles_20   __ASM volatile ("nop");___delay_cycles_19
#define ___delay_cycles_21   __ASM volatile ("nop");___delay_cycles_20
#define ___delay_cycles_22   __ASM volatile ("nop");___delay_cycles_21
#define ___delay_cycles_23   __ASM volatile ("nop");___delay_cycles_22
#define ___delay_cycles_24   __ASM volatile ("nop");___delay_cycles_23
#define ___delay_cycles_25   __ASM volatile ("nop");___delay_cycles_24
#define ___delay_cycles_26   __ASM volatile ("nop");___delay_cycles_25
#define ___delay_cycles_27   __ASM volatile ("nop");___delay_cycles_26
#define ___delay_cycles_28   __ASM volatile ("nop");___delay_cycles_27
#define ___delay_cycles_29   __ASM volatile ("nop");___delay_cycles_28
#define ___delay_cycles_30   __ASM volatile ("nop");___delay_cycles_29
#define ___delay_cycles_31   __ASM volatile ("nop");___delay_cycles_30
#define ___delay_cycles_32   __ASM volatile ("nop");___delay_cycles_31
#define ___delay_cycles_33   __ASM volatile ("nop");___delay_cycles_32
#define ___delay_cycles_34   __ASM volatile ("nop");___delay_cycles_33
#define ___delay_cycles_35   __ASM volatile ("nop");___delay_cycles_34
#define ___delay_cycles_36   __ASM volatile ("nop");___delay_cycles_35
#define ___delay_cycles_37   __ASM volatile ("nop");___delay_cycles_36
#define ___delay_cycles_38   __ASM volatile ("nop");___delay_cycles_37
#define ___delay_cycles_39   __ASM volatile ("nop");___delay_cycles_38
#define ___delay_cycles_40   __ASM volatile ("nop");___delay_cycles_39
#define ___delay_cycles_41   __ASM volatile ("nop");___delay_cycles_40
#define ___delay_cycles_42   __ASM volatile ("nop");___delay_cycles_41
#define ___delay_cycles_43   __ASM volatile ("nop");___delay_cycles_42
#define ___delay_cycles_44   __ASM volatile ("nop");___delay_cycles_43
#define ___delay_cycles_45   __ASM volatile ("nop");___delay_cycles_44
#define ___delay_cycles_46   __ASM volatile ("nop");___delay_cycles_45
#define ___delay_cycles_47   __ASM volatile ("nop");___delay_cycles_46
#define ___delay_cycles_48   __ASM volatile ("nop");___delay_cycles_47
#define ___delay_cycles_49   __ASM volatile ("nop");___delay_cycles_48
#define ___delay_cycles_50   __ASM volatile ("nop");___delay_cycles_49
#define ___delay_cycles_51   __ASM volatile ("nop");___delay_cycles_50
#define ___delay_cycles_52   __ASM volatile ("nop");___delay_cycles_51
#define ___delay_cycles_53   __ASM volatile ("nop");___delay_cycles_52
#define ___delay_cycles_54   __ASM volatile ("nop");___delay_cycles_53
#define ___delay_cycles_55   __ASM volatile ("nop");___delay_cycles_54
#define ___delay_cycles_56   __ASM volatile ("nop");___delay_cycles_55
#define ___delay_cycles_57   __ASM volatile ("nop");___delay_cycles_56
#define ___delay_cycles_58   __ASM volatile ("nop");___delay_cycles_57
#define ___delay_cycles_59   __ASM volatile ("nop");___delay_cycles_58
#define ___delay_cycles_60   __ASM volatile ("nop");___delay_cycles_59
#define ___delay_cycles_61   __ASM volatile ("nop");___delay_cycles_60
#define ___delay_cycles_62   __ASM volatile ("nop");___delay_cycles_61
#define ___delay_cycles_63   __ASM volatile ("nop");___delay_cycles_62
#define ___delay_cycles_64   __ASM volatile ("nop");___delay_cycles_63
#define ___delay_cycles_65   __ASM volatile ("nop");___delay_cycles_64
#define ___delay_cycles_66   __ASM volatile ("nop");___delay_cycles_65
#define ___delay_cycles_67   __ASM volatile ("nop");___delay_cycles_66
#define ___delay_cycles_68   __ASM volatile ("nop");___delay_cycles_67
#define ___delay_cycles_69   __ASM volatile ("nop");___delay_cycles_68
#define ___delay_cycles_70   __ASM volatile ("nop");___delay_cycles_69
#define ___delay_cycles_71   __ASM volatile ("nop");___delay_cycles_70
#define ___delay_cycles_72   __ASM volatile ("nop");___delay_cycles_71
#define ___delay_cycles_73   __ASM volatile ("nop");___delay_cycles_72
#define ___delay_cycles_74   __ASM volatile ("nop");___delay_cycles_73
#define ___delay_cycles_75   __ASM volatile ("nop");___delay_cycles_74
#define ___delay_cycles_76   __ASM volatile ("nop");___delay_cycles_75
#define ___delay_cycles_77   __ASM volatile ("nop");___delay_cycles_76
#define ___delay_cycles_78   __ASM volatile ("nop");___delay_cycles_77
#define ___delay_cycles_79   __ASM volatile ("nop");___delay_cycles_78
#define ___delay_cycles_80   __ASM volatile ("nop");___delay_cycles_79
#define ___delay_cycles_81   __ASM volatile ("nop");___delay_cycles_80
#define ___delay_cycles_82   __ASM volatile ("nop");___delay_cycles_81
#define ___delay_cycles_83   __ASM volatile ("nop");___delay_cycles_82
#define ___delay_cycles_84   __ASM volatile ("nop");___delay_cycles_83
#define ___delay_cycles_85   __ASM volatile ("nop");___delay_cycles_84
#define ___delay_cycles_86   __ASM volatile ("nop");___delay_cycles_85
#define ___delay_cycles_87   __ASM volatile ("nop");___delay_cycles_86
#define ___delay_cycles_88   __ASM volatile ("nop");___delay_cycles_87
#define ___delay_cycles_89   __ASM volatile ("nop");___delay_cycles_88
#define ___delay_cycles_90   __ASM volatile ("nop");___delay_cycles_89
#define ___delay_cycles_91   __ASM volatile ("nop");___delay_cycles_90
#define ___delay_cycles_92   __ASM volatile ("nop");___delay_cycles_91
#define ___delay_cycles_93   __ASM volatile ("nop");___delay_cycles_92
#define ___delay_cycles_94   __ASM volatile ("nop");___delay_cycles_93
#define ___delay_cycles_95   __ASM volatile ("nop");___delay_cycles_94
#define ___delay_cycles_96   __ASM volatile ("nop");___delay_cycles_95
#define ___delay_cycles_97   __ASM volatile ("nop");___delay_cycles_96
#define ___delay_cycles_98   __ASM volatile ("nop");___delay_cycles_97
#define ___delay_cycles_99   __ASM volatile ("nop");___delay_cycles_98
#define ___delay_cycles_100  __ASM volatile ("nop");___delay_cycles_99


/* ================================================================
 *                       Functions prototypes
 * ================================================================ */
void _delay_ms(const uint32_t ms);
void _delay_us(const uint32_t us);
void delay_ms(const uint32_t ms);
void delay_us(const uint32_t us);


#endif /* INC_DELAY_H_ */
