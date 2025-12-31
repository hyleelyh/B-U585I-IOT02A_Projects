################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Core/Startup/startup_stm32u585aiixq.s 

OBJS += \
./Core/Startup/startup_stm32u585aiixq.o 

S_DEPS += \
./Core/Startup/startup_stm32u585aiixq.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Startup/%.o: ../Core/Startup/%.s Core/Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m33 -g3 -DDEBUG -DTX_SINGLE_MODE_NON_SECURE=1 -c -I../FileX/App -I../Drivers/BSP/Components/Common -I../Drivers/BSP/Components/lps22hh -I../Drivers/BSP/Components/ism330dhcx -I../Drivers/BSP/Components/iis2mdc -I../Drivers/BSP/Components/hts221 -I../Sensors/App -I../X-CUBE-TOF1/App -I../FileX/Target -I../Middlewares/ST/netxduo/common/drivers/wifi/mxchip -I../Drivers/BSP/Components/mx_wifi/io_pattern -I../Drivers/BSP/Components/mx_wifi/core -I../Drivers/BSP/Components/mx_wifi -I../LevelX/App -I../NetXDuo/App -I../NetXDuo/Target -I../X-CUBE-TOF1/Target -I../Core/Inc -I../AZURE_RTOS/App -I../Drivers/BSP/B-U585I-IOT02A -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/netxduo/addons/dhcp -I../Middlewares/ST/netxduo/addons/web -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/filex/common/inc -I../Middlewares/ST/filex/ports/generic/inc -I../Middlewares/ST/levelx/common/inc -I../Middlewares/ST/netxduo/common/inc -I../Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Drivers/CMSIS/Include -I../Drivers/BSP/Components/vl53l5cx/modules -I../Drivers/BSP/Components/vl53l5cx/porting -I../Drivers/BSP/Components/vl53l5cx -I../LevelX/Target -I../Drivers/BSP/Components/mx25lm51245g -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Core-2f-Startup

clean-Core-2f-Startup:
	-$(RM) ./Core/Startup/startup_stm32u585aiixq.d ./Core/Startup/startup_stm32u585aiixq.o

.PHONY: clean-Core-2f-Startup

