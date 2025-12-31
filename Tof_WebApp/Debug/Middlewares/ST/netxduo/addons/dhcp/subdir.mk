################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.c \
../Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.c 

OBJS += \
./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.o \
./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.o 

C_DEPS += \
./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.d \
./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/ST/netxduo/addons/dhcp/%.o Middlewares/ST/netxduo/addons/dhcp/%.su Middlewares/ST/netxduo/addons/dhcp/%.cyclo: ../Middlewares/ST/netxduo/addons/dhcp/%.c Middlewares/ST/netxduo/addons/dhcp/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DFX_INCLUDE_USER_DEFINE_FILE -DLX_INCLUDE_USER_DEFINE_FILE -DNX_INCLUDE_USER_DEFINE_FILE -DTX_INCLUDE_USER_DEFINE_FILE -DTX_SINGLE_MODE_NON_SECURE=1 -DUSE_HAL_DRIVER -DSTM32U585xx -c -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/FileX/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/Common -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/vl53l5cx/modules -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/vl53l5cx/porting -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/aps6408 -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx_wifi -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx25lm51245g -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/common/drivers/wifi/mxchip -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/B-U585I-IOT02A -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/FileX/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/LevelX/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Core/Inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/LevelX/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/NetXDuo/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/NetXDuo/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/AZURE_RTOS/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/STM32U5xx_HAL_Driver/Inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/levelx/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx25lm51245g -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/addons/dhcp -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/addons/web -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/threadx/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/CMSIS/Device/ST/STM32U5xx/Include -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/filex/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/filex/ports/generic/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/CMSIS/Include -I../FileX/App -I../FileX/Target -I../LevelX/App -I../Core/Inc -I../LevelX/Target -I../NetXDuo/App -I../AZURE_RTOS/App -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/levelx/common/inc -I../Drivers/BSP/Components/mx25lm51245g -I../Middlewares/ST/netxduo/addons/dhcp -I../Middlewares/ST/netxduo/addons/web -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/filex/common/inc -I../Middlewares/ST/filex/ports/generic/inc -I../Middlewares/ST/netxduo/common/inc -I../Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-ST-2f-netxduo-2f-addons-2f-dhcp

clean-Middlewares-2f-ST-2f-netxduo-2f-addons-2f-dhcp:
	-$(RM) ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.cyclo ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.d ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.o ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcp_client.su ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.cyclo ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.d ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.o ./Middlewares/ST/netxduo/addons/dhcp/nxd_dhcpv6_client.su

.PHONY: clean-Middlewares-2f-ST-2f-netxduo-2f-addons-2f-dhcp

