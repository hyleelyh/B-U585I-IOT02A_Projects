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

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
/* USER CODE BEGIN inc1 */
#include "tx_port.h" /* JL */
/* USER CODE END inc1 */
/* Exported defines ----------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
void MX_TOF_Init(void);
UINT MX_TOF_Threads(VOID *memory_ptr);
/* USER CODE BEGIN FP1 */
//void MX_TOF_Process(ULONG thread_input); /* JL */
void TofSensorThread_Entry(ULONG thread_input); /* JL */
void CommandHandlerThread_Entry(ULONG thread_input);  /* JL */
/* USER CODE END FP1 */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
#define PAYLOAD_SIZE                1544
#define NX_PACKET_POOL_SIZE         (( PAYLOAD_SIZE + sizeof(NX_PACKET)) * 10)
#define DEFAULT_MEMORY_SIZE         1024
#define ARP_MEMORY_SIZE             DEFAULT_MEMORY_SIZE
#define DEFAULT_MAIN_PRIORITY       10
#define TOGGLE_LED_PRIORITY         15
#define TOF_PRIORITY				9   /* JL */
#define HID_PRIORITY				8
#define DEFAULT_PRIORITY            5
#define THREAD_MEMORY_SIZE          2 * DEFAULT_MEMORY_SIZE
#define NULL_ADDRESS                0

   /* HTTP connection port */
#define CONNECTION_PORT                  80
/* Server packet size */
#define SERVER_PACKET_SIZE               (NX_WEB_HTTP_SERVER_MIN_PACKET_SIZE * 2)
/* Server pool size */
#define SERVER_POOL_SIZE                 (SERVER_PACKET_SIZE * 4)
/* Server stack */
#define SERVER_STACK                     4096
/* USER CODE END EC */

/* USER CODE BEGIN return value */
#define NX_SUCCESS                                 0x00
#define NX_NOT_ENABLED                             0x14
/* USER CODE END return value */
/* USER CODE BEGIN type1 */

/* USER CODE END type1 */
#ifdef __cplusplus
}
#endif

#endif /* __APP_TOF_H */
