/**
  ******************************************************************************
  * @file          : app_tof.c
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

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "app_tof.h"
#include "main.h"
#include <stdio.h>

#include "custom_ranging_sensor.h"
#include "b_u585i_iot02a.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
/* uncomment following to use directly the bare driver instead of the BSP */
/* #define USE_BARE_DRIVER */
#define TIMING_BUDGET (30U) /* 5 ms < TimingBudget < 100 ms */
#define RANGING_FREQUENCY (10U) /* Ranging frequency Hz (shall be consistent with TimingBudget value) */
//#define POLLING_PERIOD (1)

/* Private variables ---------------------------------------------------------*/
#ifndef USE_BARE_DRIVER
static RANGING_SENSOR_Capabilities_t Cap;
#endif
static RANGING_SENSOR_ProfileConfig_t Profile;
static RANGING_SENSOR_Result_t Result;

/* USER CODE BEGIN de2 */
TX_THREAD TofThread;
TX_EVENT_FLAGS_GROUP g_sensor_event_flags;
#define SENSOR_DATA_READY_FLAG 0x1
extern volatile uint8_t g_uart_received_char;

//TX_SEMAPHORE g_tof_drdy_semaphore;
/* USER CODE END de2 */
//static int32_t status = 0;


/* Private function prototypes -----------------------------------------------*/
#ifdef USE_BARE_DRIVER
static uint8_t map_target_status(uint8_t status);
static int32_t convert_data_format(VL53L5CX_Object_t *pObj,
                                   VL53L5CX_ResultsData *data, RANGING_SENSOR_Result_t *pResult);
#endif
//static void MX_VL53L5CX_SimpleRanging_Init(void);
//static void MX_VL53L5CX_SimpleRanging_Process(void);
/*static void print_result(RANGING_SENSOR_Result_t *Result);
static void toggle_resolution(void);
static void toggle_signal_and_ambient(void);
static void clear_screen(void);
static void display_commands_banner(void);
static void handle_cmd(uint8_t cmd);
static uint8_t get_key(void);*/
//static uint32_t com_has_data(void);

/*UINT MX_TOF_Init(VOID *memory_ptr)
{
	  //UINT status;
	  UINT ret = TX_SUCCESS;
	  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  // Initialize the peripherals and the TOF components

  //MX_VL53L5CX_SimpleRanging_Init();
  // Allocate the TOF thread stack. JL
	ret = tx_byte_allocate(byte_pool, (VOID **) &tof_memory, 2 * DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

	// Check TOF thread memory allocation.
	if (ret != TX_SUCCESS)
	{
	printf("Tof thread allocation failed: 0x%02x\n", ret);
	Error_Handler();
	}

	//  create the TOF control thread
	ret = tx_thread_create(&TofThread, "TOF control Thread", TofSensorThread_Entry, 0, tof_memory, 2 * DEFAULT_MEMORY_SIZE,
					   TOF_PRIORITY, TOF_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START);

	if (ret != TX_SUCCESS)
	{
	return TX_THREAD_ERROR;
	}

	return ret;
}*/


 /* LM background task */


/*static void MX_VL53L5CX_SimpleRanging_Init(void)
{

  UINT status = BSP_ERROR_NONE;
  printf("\033[2H\033[2J");
  printf("Sensor initialization...\n");

  status = CUSTOM_RANGING_SENSOR_Init(CUSTOM_VL53L5CX);

  if (status != BSP_ERROR_NONE)
  {
    printf("CUSTOM_RANGING_SENSOR_Init failed\n");
    while (1);
  }
}*/

#ifdef USE_BARE_DRIVER
static void MX_VL53L5CX_SimpleRanging_Process(void)
{
  VL53L5CX_Object_t *pL5obj = CUSTOM_RANGING_CompObj[CUSTOM_VL53L5CX];
  static VL53L5CX_ResultsData data;

  Profile.RangingProfile = RS_PROFILE_4x4_CONTINUOUS;
  Profile.TimingBudget = TIMING_BUDGET;
  Profile.Frequency = RANGING_FREQUENCY; /* Ranging frequency Hz (shall be consistent with TimingBudget value) */
  Profile.EnableAmbient = 0; /* Enable: 1, Disable: 0 */
  Profile.EnableSignal = 0; /* Enable: 1, Disable: 0 */

  pL5obj->IsAmbientEnabled = Profile.EnableAmbient;
  pL5obj->IsSignalEnabled = Profile.EnableSignal;

  /*
     use case VL53L5CX_PROFILE_4x4_CONTINUOUS:
  */
  status = vl53l5cx_set_resolution(&(pL5obj->Dev), VL53L5CX_RESOLUTION_4X4);
  status |= vl53l5cx_set_ranging_mode(&(pL5obj->Dev), VL53L5CX_RANGING_MODE_CONTINUOUS);
  status |= vl53l5cx_set_integration_time_ms(&(pL5obj->Dev), TIMING_BUDGET);
  status |= vl53l5cx_set_ranging_frequency_hz(&(pL5obj->Dev), RANGING_FREQUENCY);

  if (status != VL53L5CX_STATUS_OK)
  {
    printf("ERROR : Configuration programming error!\n\n");
    while (1);
  }

  status = vl53l5cx_start_ranging(&(pL5obj->Dev));
  if (status != VL53L5CX_STATUS_OK)
  {
    printf("vl53l5cx_start_ranging failed\n");
    while (1);
  }

  while (1)
  {
    /* interrupt mode */
    if (ToF_EventDetected != 0)
    {
      ToF_EventDetected = 0;

      status = vl53l5cx_get_ranging_data(&(pL5obj->Dev), &data);

      if (status == VL53L5CX_STATUS_OK)
      {
        /*
         Convert the data format to Result format.
         Note that you can print directly from data format
        */
        if (convert_data_format(pL5obj, &data, &Result) < 0)
        {
          printf("convert_data_format failed\n");
          while (1);
        }
        print_result(&Result);
      }
    }

    if (com_has_data())
    {
      handle_cmd(get_key());
    }
  }
}
#else
void TofSensorThread_EntryH(ULONG thread_input){}
void TofSensorThread_Entry(ULONG thread_input)
{
    UINT      status;
    ULONG     actual_flags;
    uint32_t  Id;


    printf("..........\n");

    status = CUSTOM_RANGING_SENSOR_Init(CUSTOM_VL53L5CX);
    printf("Sensor initialization done...\n");

    if (status != BSP_ERROR_NONE)
    {
	  printf("CUSTOM_RANGING_SENSOR_Init failed: 0x%02x\n", status);
	  while (1);
    }
    //MX_VL53L5CX_SimpleRanging_Init();
    /* ----- One-Time Sensor Initialization ----- */
    CUSTOM_RANGING_SENSOR_ReadID(CUSTOM_VL53L5CX, &Id);
    CUSTOM_RANGING_SENSOR_GetCapabilities(CUSTOM_VL53L5CX, &Cap);

    Profile.RangingProfile = RS_PROFILE_8x8_AUTONOMOUS;  //RS_PROFILE_8x8_CONTINUOUS
    Profile.TimingBudget = TIMING_BUDGET;
    Profile.Frequency = RANGING_FREQUENCY;
    Profile.EnableAmbient = 0;
    Profile.EnableSignal = 0;

    CUSTOM_RANGING_SENSOR_ConfigProfile(CUSTOM_VL53L5CX, &Profile);
    status = CUSTOM_RANGING_SENSOR_Start(CUSTOM_VL53L5CX, RS_MODE_ASYNC_CONTINUOUS);  //RS_MODE_BLOCKING_CONTINUOUS

    if (status != BSP_ERROR_NONE)
    {
        printf("CRITICAL: RANGING_SENSOR_Start failed. Deleting this thread.\n");
        tx_thread_delete(tx_thread_identify()); // Gracefully exit instead of halting
        return;
    }

    /* ----- Main Event-Driven Loop ----- */
    while (1)
    {
    	// 1. Wait forever for the semaphore.
        /*if (tx_semaphore_get(&g_tof_drdy_semaphore, TX_WAIT_FOREVER) != TX_SUCCESS)
        {
          // This should not happen. If it does, handle the error.
          printf("Tof drdy Semaphore get error!\n");
          continue;
        }*/
        tx_event_flags_get(&g_sensor_event_flags, SENSOR_DATA_READY_FLAG,
                                   TX_AND_CLEAR, &actual_flags, TX_WAIT_FOREVER);
        // 2. Get the ranging data from the sensor.
        // The ISR has woken us up!
        status = CUSTOM_RANGING_SENSOR_GetDistance(CUSTOM_VL53L5CX, &Result);
        //printf("result = %lu\n", Result.ZoneResult[0].Distance[0]);
        if (status != BSP_ERROR_NONE)
        {
        	printf("Sensor get data error! Retrying on next interrupt.\n");
            // Do NOT lock up. Simply skip this frame and wait for the next interrupt.
            continue;
        }
        // 3. Acquire the mutex to get exclusive access to the shared data.
        if (tx_mutex_get(&g_tof_data_mutex, 100) == TX_SUCCESS)
        {
          // --- CRITICAL SECTION START ---

          // 4. Copy the freshly read data into the global shared structure.
          // Example: memcpy(g_tof_data.distance_mm, RangingData.distance_mm, sizeof(g_tof_data.distance_mm));

		  for (int i = 0; i < 64; i++)
		  {
			// Check if the measurement for this specific zone is valid.
			// The VL53L5CX API indicates a status of 5 means the data is valid.
			// A status of 0 can mean no target was found. Other values are errors.
			// For simplicity, we can check for a valid target. A simple approach is to check NumberOfTargets.
			// A more robust way is to check the zone's status. Let's assume the first target is the one we want.
			if (Result.ZoneResult[i].NumberOfTargets > 0)
			{
			  // The source is Result.ZoneResult[i].Distance[0] (a uint32_t).
			  // The destination is g_tof_data.distance_mm[i] (a uint16_t).
			  // We perform an explicit type cast. This is safe as long as the
			  // distance is less than 65535 mm, which it always will be.
			  g_tof_data.distance_mm[i] = (uint16_t)Result.ZoneResult[i].Distance[0];
			}
			else
			{
			  // No target was detected in this zone, or the reading was invalid.
			  // Store a special value, e.g., 0 or a max value like 65535,
			  // to indicate this on your web page.
			  g_tof_data.distance_mm[i] = 0;
			}
          }
          g_tof_data.timestamp = tx_time_get();
          g_tof_data.frame_count++;
          //printf("data = %u\n", g_tof_data.distance_mm[0]);

          // --- CRITICAL SECTION END ---

          // 5. Release the mutex so the web server thread can access the data.
          tx_mutex_put(&g_tof_data_mutex);
          tx_thread_sleep(100); // Read every 100ms
        }
    }
}

/* USER CODE BEGIN EXTI_Callback */
/** is implemented in app_tof_pin_conf.c
  * @brief  EXTI line detection callback.
  * @param  GPIO_Pin: Specifies the port pin connected to the EXTI line.
  * @retval None
  */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
   /*Check if the interrupt is from our sensor's GPIO pin.
   * This is important because this single callback is shared by ALL
   * external interrupts in your project.*/

  if (GPIO_Pin == TOF_INT_Pin) // Mems_VLX_GPIO_Pin is the #define from main.h for PH3
 {
	  // The only job of the ISR is to signal the waiting thread.
      // This is extremely fast.
      // It's safe to call from an ISR context.
      //tx_semaphore_put(&g_tof_drdy_semaphore);
	  UINT status = tx_event_flags_set(&g_sensor_event_flags, SENSOR_DATA_READY_FLAG, TX_OR);

	       /*Optional: Check status for debugging, though it rarely fails if the object is valid*/
	      if (status != TX_SUCCESS)
	      {
	        while(1)
	        {
	        }
	      	// Handle error, maybe by incrementing a global error counter
	      }
  }
}
/* USER CODE END EXTI_Callback */

/* USER CODE END code1 */



#endif /* USE_BARE_DRIVER */




#ifdef USE_BARE_DRIVER
static uint8_t map_target_status(uint8_t status)
{
  uint8_t ret;

  if ((status == 5U) || (status == 9U))
  {
    ret = 0U; /* ranging is OK */
  }
  else if (status == 0U)
  {
    ret = 255U; /* no update */
  }
  else
  {
    ret = status; /* return device status otherwise */
  }

  return ret;
}

static int32_t convert_data_format(VL53L5CX_Object_t *pObj,
                                   VL53L5CX_ResultsData *data, RANGING_SENSOR_Result_t *pResult)
{
  int32_t ret;
  uint8_t i, j;
  uint8_t resolution;
  uint8_t target_status;

  if ((pObj == NULL) || (pResult == NULL))
  {
    ret = VL53L5CX_INVALID_PARAM;
  }
  else if (vl53l5cx_get_resolution(&pObj->Dev, &resolution) != VL53L5CX_STATUS_OK)
  {
    ret = VL53L5CX_ERROR;
  }
  else
  {
    pResult->NumberOfZones = resolution;

    for (i = 0; i < resolution; i++)
    {
      pResult->ZoneResult[i].NumberOfTargets = data->nb_target_detected[i];

      for (j = 0; j < data->nb_target_detected[i]; j++)
      {
        pResult->ZoneResult[i].Distance[j] = (uint32_t)data->distance_mm[(VL53L5CX_NB_TARGET_PER_ZONE * i) + j];

        /* return Ambient value if ambient rate output is enabled */
        if (pObj->IsAmbientEnabled == 1U)
        {
          /* apply ambient value to all targets in a given zone */
          pResult->ZoneResult[i].Ambient[j] = (float_t)data->ambient_per_spad[i];
        }
        else
        {
          pResult->ZoneResult[i].Ambient[j] = 0.0f;
        }

        /* return Signal value if signal rate output is enabled */
        if (pObj->IsSignalEnabled == 1U)
        {
          pResult->ZoneResult[i].Signal[j] =
            (float_t)data->signal_per_spad[(VL53L5CX_NB_TARGET_PER_ZONE * i) + j];
        }
        else
        {
          pResult->ZoneResult[i].Signal[j] = 0.0f;
        }

        target_status = data->target_status[(VL53L5CX_NB_TARGET_PER_ZONE * i) + j];
        pResult->ZoneResult[i].Status[j] = map_target_status(target_status);
      }
    }

    ret = VL53L5CX_OK;
  }

  return ret;
}
#endif

#ifdef __cplusplus
}
#endif
