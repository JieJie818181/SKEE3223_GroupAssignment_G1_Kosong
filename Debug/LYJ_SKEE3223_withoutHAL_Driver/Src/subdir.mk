################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.c \
../LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.c \
../LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.c \
../LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.c 

OBJS += \
./LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.o \
./LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.o \
./LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.o \
./LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.o 

C_DEPS += \
./LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.d \
./LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.d \
./LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.d \
./LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.d 


# Each subdirectory must supply rules for building sources it contributes
LYJ_SKEE3223_withoutHAL_Driver/Src/%.o LYJ_SKEE3223_withoutHAL_Driver/Src/%.su LYJ_SKEE3223_withoutHAL_Driver/Src/%.cyclo: ../LYJ_SKEE3223_withoutHAL_Driver/Src/%.c LYJ_SKEE3223_withoutHAL_Driver/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/STM32Lim/STM32CudeIDELim/WorkSpaceLim/SKEE3223_GroupAssignment_G1_kosong/LYJ_SKEE3223_withoutHAL_Driver/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-LYJ_SKEE3223_withoutHAL_Driver-2f-Src

clean-LYJ_SKEE3223_withoutHAL_Driver-2f-Src:
	-$(RM) ./LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.cyclo ./LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.d ./LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.o ./LYJ_SKEE3223_withoutHAL_Driver/Src/common_without_hal_limyongjie.su ./LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.cyclo ./LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.d ./LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.o ./LYJ_SKEE3223_withoutHAL_Driver/Src/fc51_sensor_without_hal_limyongjie.su ./LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.cyclo ./LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.d ./LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.o ./LYJ_SKEE3223_withoutHAL_Driver/Src/led_without_hal_limyongjie.su ./LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.cyclo ./LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.d ./LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.o ./LYJ_SKEE3223_withoutHAL_Driver/Src/three_digit_seven_segment_without_hal_limyongjie.su

.PHONY: clean-LYJ_SKEE3223_withoutHAL_Driver-2f-Src

