################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_close.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_open.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.c \
../Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.c 

OBJS += \
./Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_close.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_open.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.o \
./Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.o 

C_DEPS += \
./Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_close.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_open.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.d \
./Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/ST/levelx/common/src/%.o Middlewares/ST/levelx/common/src/%.su Middlewares/ST/levelx/common/src/%.cyclo: ../Middlewares/ST/levelx/common/src/%.c Middlewares/ST/levelx/common/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DFX_INCLUDE_USER_DEFINE_FILE -DLX_INCLUDE_USER_DEFINE_FILE -DNX_INCLUDE_USER_DEFINE_FILE -DTX_INCLUDE_USER_DEFINE_FILE -DTX_SINGLE_MODE_NON_SECURE=1 -DUSE_HAL_DRIVER -DSTM32U585xx -c -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/FileX/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/Common -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/vl53l5cx/modules -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/vl53l5cx/porting -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/aps6408 -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx_wifi -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx25lm51245g -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/common/drivers/wifi/mxchip -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/B-U585I-IOT02A -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/FileX/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/LevelX/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Core/Inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/LevelX/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/NetXDuo/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/NetXDuo/Target -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/AZURE_RTOS/App -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/STM32U5xx_HAL_Driver/Inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/levelx/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/BSP/Components/mx25lm51245g -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/addons/dhcp -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/addons/web -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/threadx/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/CMSIS/Device/ST/STM32U5xx/Include -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/filex/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/filex/ports/generic/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/common/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I/home/julius/STM32CubeIDE/MCU_Package/Tof_WebApp/Drivers/CMSIS/Include -I../FileX/App -I../FileX/Target -I../LevelX/App -I../Core/Inc -I../LevelX/Target -I../NetXDuo/App -I../AZURE_RTOS/App -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/levelx/common/inc -I../Drivers/BSP/Components/mx25lm51245g -I../Middlewares/ST/netxduo/addons/dhcp -I../Middlewares/ST/netxduo/addons/web -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/filex/common/inc -I../Middlewares/ST/filex/ports/generic/inc -I../Middlewares/ST/netxduo/common/inc -I../Middlewares/ST/netxduo/ports/cortex_m33/gnu/inc -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-ST-2f-levelx-2f-common-2f-src

clean-Middlewares-2f-ST-2f-levelx-2f-common-2f-src:
	-$(RM) ./Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_block_reclaim.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_close.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_close.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_close.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_close.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_defragment.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_block_erase.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_read.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_driver_write.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_extended_cache_enable.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_initialize.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_logical_sector_find.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_next_block_to_erase_find.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_open.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_open.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_open.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_open.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_partial_defragment.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_physical_sector_allocate.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_mapping_cache_invalidate.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_read.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_release.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_sector_write.su ./Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.cyclo ./Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.d ./Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.o ./Middlewares/ST/levelx/common/src/lx_nor_flash_system_error.su

.PHONY: clean-Middlewares-2f-ST-2f-levelx-2f-common-2f-src

