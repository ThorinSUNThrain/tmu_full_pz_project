################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/adc.c \
../Core/Src/app.c \
../Core/Src/app_states.c \
../Core/Src/delay.c \
../Core/Src/detCtrl.c \
../Core/Src/external_events.c \
../Core/Src/f_math.c \
../Core/Src/indication.c \
../Core/Src/internal_events.c \
../Core/Src/lis2dw12_platform.c \
../Core/Src/lis2dw12_reg.c \
../Core/Src/main.c \
../Core/Src/mmc_5983ma_platform.c \
../Core/Src/mmc_5983ma_reg.c \
../Core/Src/pwr_gen.c \
../Core/Src/rtc.c \
../Core/Src/signal_pin.c \
../Core/Src/stm32g0xx_hal_msp.c \
../Core/Src/stm32g0xx_it.c \
../Core/Src/switch_mode.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32g0xx.c 

OBJS += \
./Core/Src/adc.o \
./Core/Src/app.o \
./Core/Src/app_states.o \
./Core/Src/delay.o \
./Core/Src/detCtrl.o \
./Core/Src/external_events.o \
./Core/Src/f_math.o \
./Core/Src/indication.o \
./Core/Src/internal_events.o \
./Core/Src/lis2dw12_platform.o \
./Core/Src/lis2dw12_reg.o \
./Core/Src/main.o \
./Core/Src/mmc_5983ma_platform.o \
./Core/Src/mmc_5983ma_reg.o \
./Core/Src/pwr_gen.o \
./Core/Src/rtc.o \
./Core/Src/signal_pin.o \
./Core/Src/stm32g0xx_hal_msp.o \
./Core/Src/stm32g0xx_it.o \
./Core/Src/switch_mode.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32g0xx.o 

C_DEPS += \
./Core/Src/adc.d \
./Core/Src/app.d \
./Core/Src/app_states.d \
./Core/Src/delay.d \
./Core/Src/detCtrl.d \
./Core/Src/external_events.d \
./Core/Src/f_math.d \
./Core/Src/indication.d \
./Core/Src/internal_events.d \
./Core/Src/lis2dw12_platform.d \
./Core/Src/lis2dw12_reg.d \
./Core/Src/main.d \
./Core/Src/mmc_5983ma_platform.d \
./Core/Src/mmc_5983ma_reg.d \
./Core/Src/pwr_gen.d \
./Core/Src/rtc.d \
./Core/Src/signal_pin.d \
./Core/Src/stm32g0xx_hal_msp.d \
./Core/Src/stm32g0xx_it.d \
./Core/Src/switch_mode.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32g0xx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0plus -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G030xx -c -I../Core/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G0xx/Include -I../Drivers/CMSIS/Include -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/adc.cyclo ./Core/Src/adc.d ./Core/Src/adc.o ./Core/Src/adc.su ./Core/Src/app.cyclo ./Core/Src/app.d ./Core/Src/app.o ./Core/Src/app.su ./Core/Src/app_states.cyclo ./Core/Src/app_states.d ./Core/Src/app_states.o ./Core/Src/app_states.su ./Core/Src/delay.cyclo ./Core/Src/delay.d ./Core/Src/delay.o ./Core/Src/delay.su ./Core/Src/detCtrl.cyclo ./Core/Src/detCtrl.d ./Core/Src/detCtrl.o ./Core/Src/detCtrl.su ./Core/Src/external_events.cyclo ./Core/Src/external_events.d ./Core/Src/external_events.o ./Core/Src/external_events.su ./Core/Src/f_math.cyclo ./Core/Src/f_math.d ./Core/Src/f_math.o ./Core/Src/f_math.su ./Core/Src/indication.cyclo ./Core/Src/indication.d ./Core/Src/indication.o ./Core/Src/indication.su ./Core/Src/internal_events.cyclo ./Core/Src/internal_events.d ./Core/Src/internal_events.o ./Core/Src/internal_events.su ./Core/Src/lis2dw12_platform.cyclo ./Core/Src/lis2dw12_platform.d ./Core/Src/lis2dw12_platform.o ./Core/Src/lis2dw12_platform.su ./Core/Src/lis2dw12_reg.cyclo ./Core/Src/lis2dw12_reg.d ./Core/Src/lis2dw12_reg.o ./Core/Src/lis2dw12_reg.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/mmc_5983ma_platform.cyclo ./Core/Src/mmc_5983ma_platform.d ./Core/Src/mmc_5983ma_platform.o ./Core/Src/mmc_5983ma_platform.su ./Core/Src/mmc_5983ma_reg.cyclo ./Core/Src/mmc_5983ma_reg.d ./Core/Src/mmc_5983ma_reg.o ./Core/Src/mmc_5983ma_reg.su ./Core/Src/pwr_gen.cyclo ./Core/Src/pwr_gen.d ./Core/Src/pwr_gen.o ./Core/Src/pwr_gen.su ./Core/Src/rtc.cyclo ./Core/Src/rtc.d ./Core/Src/rtc.o ./Core/Src/rtc.su ./Core/Src/signal_pin.cyclo ./Core/Src/signal_pin.d ./Core/Src/signal_pin.o ./Core/Src/signal_pin.su ./Core/Src/stm32g0xx_hal_msp.cyclo ./Core/Src/stm32g0xx_hal_msp.d ./Core/Src/stm32g0xx_hal_msp.o ./Core/Src/stm32g0xx_hal_msp.su ./Core/Src/stm32g0xx_it.cyclo ./Core/Src/stm32g0xx_it.d ./Core/Src/stm32g0xx_it.o ./Core/Src/stm32g0xx_it.su ./Core/Src/switch_mode.cyclo ./Core/Src/switch_mode.d ./Core/Src/switch_mode.o ./Core/Src/switch_mode.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32g0xx.cyclo ./Core/Src/system_stm32g0xx.d ./Core/Src/system_stm32g0xx.o ./Core/Src/system_stm32g0xx.su

.PHONY: clean-Core-2f-Src

