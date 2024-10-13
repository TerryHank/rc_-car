################################################################################
# 自动生成的文件。不要编辑！
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BSP/Emm_V5.c \
../BSP/bsp.c \
../BSP/bsp_beep.c \
../BSP/bsp_key.c \
../BSP/bsp_mecanum_wheel.c \
../BSP/bsp_uart.c 

OBJS += \
./BSP/Emm_V5.o \
./BSP/bsp.o \
./BSP/bsp_beep.o \
./BSP/bsp_key.o \
./BSP/bsp_mecanum_wheel.o \
./BSP/bsp_uart.o 

C_DEPS += \
./BSP/Emm_V5.d \
./BSP/bsp.d \
./BSP/bsp_beep.d \
./BSP/bsp_key.d \
./BSP/bsp_mecanum_wheel.d \
./BSP/bsp_uart.d 


# Each subdirectory must supply rules for building sources it contributes
BSP/%.o BSP/%.su BSP/%.cyclo: ../BSP/%.c BSP/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xE -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../BSP -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-BSP

clean-BSP:
	-$(RM) ./BSP/Emm_V5.cyclo ./BSP/Emm_V5.d ./BSP/Emm_V5.o ./BSP/Emm_V5.su ./BSP/bsp.cyclo ./BSP/bsp.d ./BSP/bsp.o ./BSP/bsp.su ./BSP/bsp_beep.cyclo ./BSP/bsp_beep.d ./BSP/bsp_beep.o ./BSP/bsp_beep.su ./BSP/bsp_key.cyclo ./BSP/bsp_key.d ./BSP/bsp_key.o ./BSP/bsp_key.su ./BSP/bsp_mecanum_wheel.cyclo ./BSP/bsp_mecanum_wheel.d ./BSP/bsp_mecanum_wheel.o ./BSP/bsp_mecanum_wheel.su ./BSP/bsp_uart.cyclo ./BSP/bsp_uart.d ./BSP/bsp_uart.o ./BSP/bsp_uart.su

.PHONY: clean-BSP

