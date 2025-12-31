################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../LevelX/Target/lx_stm32_ospi_driver_glue.c 

OBJS += \
./LevelX/Target/lx_stm32_ospi_driver_glue.o 

C_DEPS += \
./LevelX/Target/lx_stm32_ospi_driver_glue.d 


# Each subdirectory must supply rules for building sources it contributes
LevelX/Target/%.o LevelX/Target/%.su LevelX/Target/%.cyclo: ../LevelX/Target/%.c LevelX/Target/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DFX_INCLUDE_USER_DEFINE_FILE -DLX_INCLUDE_USER_DEFINE_FILE -DNX_INCLUDE_USER_DEFINE_FILE -DTX_INCLUDE_USER_DEFINE_FILE -DTX_SINGLE_MODE_NON_SECURE=1 -DUSE_HAL_DRIVER -DSTM32U585xx -c -I../FileX/App -I../NetXDuo/Target -I../Drivers/BSP/Components/mx_wifi -I../Middlewares/ST/netxduo/common/drivers/wifi/mxchip -I../FileX/Target -I../LevelX/App -I../Core/Inc -I../LevelX/Target -I../NetXDuo/App -I../AZURE_RTOS/App -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/levelx/common/inc -I../Drivers/BSP/Components/mx25lm51245g -I../Middlewares/ST/netxduo/addons/dhcp -I../Middlewares/ST/netxduo/addons/web -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/filex/common/inc -I../Middlewares/ST/filex/ports/generic/inc -I../Middlewares/ST/netxduo/common/inc -I../Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Drivers/CMSIS/Include -I../TOF/Target -I../Drivers/BSP/B-U585I-IOT02A -I../Drivers/BSP/Components/vl53l5cx/modules -I../Drivers/BSP/Components/vl53l5cx/porting -I../Drivers/BSP/Components/vl53l5cx -I../TOF/App -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-LevelX-2f-Target

clean-LevelX-2f-Target:
	-$(RM) ./LevelX/Target/lx_stm32_ospi_driver_glue.cyclo ./LevelX/Target/lx_stm32_ospi_driver_glue.d ./LevelX/Target/lx_stm32_ospi_driver_glue.o ./LevelX/Target/lx_stm32_ospi_driver_glue.su

.PHONY: clean-LevelX-2f-Target

