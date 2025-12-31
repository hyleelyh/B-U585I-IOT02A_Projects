################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.c \
../Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.c 

OBJS += \
./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.o \
./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.o 

C_DEPS += \
./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.d \
./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/ST/netxduo/common/drivers/wifi/mxchip/%.o Middlewares/ST/netxduo/common/drivers/wifi/mxchip/%.su Middlewares/ST/netxduo/common/drivers/wifi/mxchip/%.cyclo: ../Middlewares/ST/netxduo/common/drivers/wifi/mxchip/%.c Middlewares/ST/netxduo/common/drivers/wifi/mxchip/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32U585xx -DFX_INCLUDE_USER_DEFINE_FILE -DLX_INCLUDE_USER_DEFINE_FILE -DNX_INCLUDE_USER_DEFINE_FILE -DTX_INCLUDE_USER_DEFINE_FILE -DTX_SINGLE_MODE_NON_SECURE=1 -c -I../Core/Inc -I../Drivers/BSP/Components/lps22hh -I../Drivers/BSP/Components/ism330dhcx -I../Drivers/BSP/Components/iis2mdc -I../Drivers/BSP/Components/Common -I../NetXDuo/Target -I../Middlewares/ST/netxduo/common/drivers/wifi/mxchip -I../Drivers/BSP/Components/mx_wifi/core -I../Drivers/BSP/Components/mx_wifi/io_pattern -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Drivers/CMSIS/Include -I../FileX/App -I../Sensors/App -I../FileX/Target -I../LevelX/App -I../NetXDuo/App -I../X-CUBE-TOF1/Target -I../X-CUBE-TOF1/App -I../AZURE_RTOS/App -I../Drivers/BSP/B-U585I-IOT02A -I../Middlewares/ST/netxduo/addons/dhcp -I../Middlewares/ST/netxduo/addons/web -I../Middlewares/ST/threadx/common/inc -I../Middlewares/ST/filex/common/inc -I../Middlewares/ST/filex/ports/generic/inc -I../Middlewares/ST/levelx/common/inc -I../Middlewares/ST/netxduo/common/inc -I../Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Drivers/BSP/Components/vl53l5cx/modules -I../Drivers/BSP/Components/vl53l5cx/porting -I../Drivers/BSP/Components/vl53l5cx -I../Drivers/BSP/Components/hts221 -I../Drivers/BSP/Components/mx_wifi -I../LevelX/Target -I../Drivers/BSP/Components/mx25lm51245g -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-ST-2f-netxduo-2f-common-2f-drivers-2f-wifi-2f-mxchip

clean-Middlewares-2f-ST-2f-netxduo-2f-common-2f-drivers-2f-wifi-2f-mxchip:
	-$(RM) ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.cyclo ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.d ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.o ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/mx_wifi_azure_rtos.su ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.cyclo ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.d ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.o ./Middlewares/ST/netxduo/common/drivers/wifi/mxchip/nx_driver_emw3080.su

.PHONY: clean-Middlewares-2f-ST-2f-netxduo-2f-common-2f-drivers-2f-wifi-2f-mxchip

