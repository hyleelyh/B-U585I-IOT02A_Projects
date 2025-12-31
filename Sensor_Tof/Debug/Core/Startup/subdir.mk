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
	arm-none-eabi-gcc -mcpu=cortex-m33 -g3 -DDEBUG -DTX_SINGLE_MODE_NON_SECURE=1 -c -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/FileX/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/FileX/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/LevelX/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Core/Inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/LevelX/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/NetXDuo/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/AZURE_RTOS/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/STM32U5xx_HAL_Driver/Inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/levelx/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx25lm51245g -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/addons/dhcp -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/addons/web -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/threadx/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/CMSIS/Device/ST/STM32U5xx/Include -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/filex/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/filex/ports/generic/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/CMSIS/Include -I../FileX/App -I../FileX/Target -I../LevelX/App -I../Core/Inc -I../LevelX/Target -I../NetXDuo/App -I../AZURE_RTOS/App -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/levelx/common/inc -I../Drivers/BSP/Components/mx25lm51245g -I../Middlewares/ST/netxduo/addons/dhcp -I../Middlewares/ST/netxduo/addons/web -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/filex/common/inc -I../Middlewares/ST/filex/ports/generic/inc -I../Middlewares/ST/netxduo/common/inc -I../Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Drivers/CMSIS/Include -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Core-2f-Startup

clean-Core-2f-Startup:
	-$(RM) ./Core/Startup/startup_stm32u585aiixq.d ./Core/Startup/startup_stm32u585aiixq.o

.PHONY: clean-Core-2f-Startup

