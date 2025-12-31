/**
  ******************************************************************************
  * @file          : app_tof.h
  * @author        : IMG SW Application Team
  * @brief         : This file provides code for the configuration
  *                  of the STMicroelectronics.X-CUBE-TOF1.3.4.3 instances.
  ******************************************************************************
  *
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __APP_TOF_H
#define __APP_TOF_H

#ifndef INC_TOF_SENSOR_H_
#define INC_TOF_SENSOR_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
/* USER CODE BEGIN inc1 */
#include <stdint.h>
#include "tx_api.h" // ThreadX main header
#include "tx_port.h" /* JL */
#include "app_netxduo.h"

/* USER CODE END inc1 */
/* Exported defines ----------------------------------------------------------*/
/* USER CODE BEGIN Type_Def1 */
// The shared data structure that both the sensor and web server will use
typedef struct {
    uint32_t timestamp;
    uint16_t distance_mm[64]; // 8x8 grid
    uint32_t frame_count;
    // Environment Data
    float    temperature_c;
    float    humidity_rh;
    float    pressure_mbar;
    // Motion Data
    int16_t  accel_x, accel_y, accel_z;
    int16_t  gyro_x, gyro_y, gyro_z;
    int16_t  magneto_x, magneto_y, magneto_z;
} ToF_Data_t;
/* USER CODE END Type_Def1 */

/* USER CODE BEGIN Type_Decl1 */
// Declare these as 'extern' so other files can access them.
// The actual variable will be defined in a .c file (e.g., app_netxduo.c for now).
extern ToF_Data_t g_tof_data;
extern TX_MUTEX     g_tof_data_mutex;

/* USER CODE END Type_Decl1 */
/* Exported functions --------------------------------------------------------*/
UINT MX_TOF_Init(VOID *memory_ptr);
/* USER CODE BEGIN FP1 */

void TofSensorThread_Entry(ULONG thread_input); /* JL */
//void CommandHandlerThread_Entry(ULONG thread_input);  /* JL */
/* USER CODE END FP1 */
#ifdef __cplusplus
}
#endif

#endif /* INC_TOF_SENSOR_H_ */
#endif /* __APP_TOF_H */
