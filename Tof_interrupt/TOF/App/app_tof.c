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

/* USER CODE BEGIN inc1 */
#include "app_azure_rtos.h"

/* USER CODE END inc1 */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN de1 */
TX_EVENT_FLAGS_GROUP g_sensor_event_flags;
#define SENSOR_DATA_READY_FLAG 0x1
extern volatile uint8_t g_uart_received_char;
/* App memory pointer. */
UCHAR   *pointer;
/* USER CODE END de1 */
/* Private define ------------------------------------------------------------*/
/* uncomment following to use directly the bare driver instead of the BSP */
/* #define USE_BARE_DRIVER */
#define TIMING_BUDGET (30U) /* 5 ms < TimingBudget < 100 ms */
#define RANGING_FREQUENCY (10U) /* Ranging frequency Hz (shall be consistent with TimingBudget value) */
#define POLLING_PERIOD (1)

/* Private variables ---------------------------------------------------------*/
#ifndef USE_BARE_DRIVER
static RANGING_SENSOR_Capabilities_t Cap;
#endif
static RANGING_SENSOR_ProfileConfig_t Profile;
static RANGING_SENSOR_Result_t Result;

static int32_t status = 0;
volatile uint8_t ToF_EventDetected = 0;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
TX_THREAD TofThread;
TX_THREAD HIDThread;
TX_SEMAPHORE g_uart_rx_semaphore;
/* USER CODE END PFP */
#ifdef USE_BARE_DRIVER
static uint8_t map_target_status(uint8_t status);
static int32_t convert_data_format(VL53L5CX_Object_t *pObj,
                                   VL53L5CX_ResultsData *data, RANGING_SENSOR_Result_t *pResult);
#endif
static void MX_VL53L5CX_SimpleRanging_Init(void);
//static void MX_VL53L5CX_SimpleRanging_Process(void);
static void print_result(RANGING_SENSOR_Result_t *Result);
static void toggle_resolution(void);
static void toggle_signal_and_ambient(void);
static void clear_screen(void);
static void display_commands_banner(void);
static void handle_cmd(uint8_t cmd);
static uint8_t get_key(void);
//static uint32_t com_has_data(void);

void MX_TOF_Init(void)
{
  /* USER CODE BEGIN TOF_Init_PreTreatment */

  /* USER CODE END TOF_Init_PreTreatment */

  /* Initialize the peripherals and the TOF components */

  MX_VL53L5CX_SimpleRanging_Init();

  /* USER CODE BEGIN TOF_Init_PostTreatment */
}

/* USER CODE BEGIN TOF_threads */
UINT MX_TOF_Threads(VOID *memory_ptr)
{
  /* USER CODE BEGIN SV */
  UINT ret = NX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  /* USER CODE END SV */

  ret = tx_semaphore_create(&g_uart_rx_semaphore, "UART RX Semaphore", 0);
  if (ret != TX_SUCCESS)
  {
      Error_Handler();
  }

  /* Allocate the TOF thread stack. JL*/
    ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

    /* Check TOF thread memory allocation. */
    if (ret != NX_SUCCESS)
    {
      printf("Tof thread allocation failed: 0x%02x\n", ret);
      Error_Handler();
    }

    /* create the TOF control thread */
    ret = tx_thread_create(&TofThread, "TOF control Thread", TofSensorThread_Entry, 0, pointer, DEFAULT_MEMORY_SIZE,
                           TOF_PRIORITY, TOF_PRIORITY, TX_NO_TIME_SLICE, TX_AUTO_START);

    if (ret != TX_SUCCESS)
    {
      return NX_NOT_ENABLED;
    }


    /* Allocate the HID thread stack. JL*/
    ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

    /* Check HID thread memory allocation. */
    if (ret != NX_SUCCESS)
    {
      printf("HID thread allocation failed: 0x%02x\n", ret);
      Error_Handler();
    }

    /* create the HID control thread */
    ret = tx_thread_create(&HIDThread, "HID control Thread", CommandHandlerThread_Entry, 0, pointer, DEFAULT_MEMORY_SIZE,
                           HID_PRIORITY, HID_PRIORITY, TX_NO_TIME_SLICE, TX_AUTO_START);

    if (ret != TX_SUCCESS)
    {
      return NX_NOT_ENABLED;
    }


  /* USER CODE END TOF_Init_PostTreatment */
  return ret;
}
/* USER CODE END TOF_threads */

/*
 * LM background task
 */
/*void MX_TOF_Process(void)
{
   USER CODE BEGIN TOF_Process_PreTreatment

   USER CODE END TOF_Process_PreTreatment

  MX_VL53L5CX_SimpleRanging_Process();

   USER CODE BEGIN TOF_Process_PostTreatment

   USER CODE END TOF_Process_PostTreatment
}*/

static void MX_VL53L5CX_SimpleRanging_Init(void)
{
  /* Initialize Virtual COM Port */
  BSP_COM_Init(COM1);

  printf("\033[2H\033[2J");
  printf("Sensor initialization...\n");

  status = CUSTOM_RANGING_SENSOR_Init(CUSTOM_VL53L5CX);

  if (status != BSP_ERROR_NONE)
  {
    printf("CUSTOM_RANGING_SENSOR_Init failed\n");
    while (1);
  }
}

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
/*static void MX_VL53L5CX_SimpleRanging_Process(void)
{
  uint32_t Id;

  CUSTOM_RANGING_SENSOR_ReadID(CUSTOM_VL53L5CX, &Id);
  CUSTOM_RANGING_SENSOR_GetCapabilities(CUSTOM_VL53L5CX, &Cap);

  Profile.RangingProfile = RS_PROFILE_4x4_CONTINUOUS;
  Profile.TimingBudget = TIMING_BUDGET;
  Profile.Frequency = RANGING_FREQUENCY;  Ranging frequency Hz (shall be consistent with TimingBudget value)
  Profile.EnableAmbient = 0;  Enable: 1, Disable: 0
  Profile.EnableSignal = 0;  Enable: 1, Disable: 0

   set the profile if different from default one
  CUSTOM_RANGING_SENSOR_ConfigProfile(CUSTOM_VL53L5CX, &Profile);

  status = CUSTOM_RANGING_SENSOR_Start(CUSTOM_VL53L5CX, RS_MODE_ASYNC_CONTINUOUS);

  if (status != BSP_ERROR_NONE)
  {
    printf("CUSTOM_RANGING_SENSOR_Start failed\n");
    while (1);
  }

  while (1)
  {
     interrupt mode
    if (ToF_EventDetected != 0)
    {
      ToF_EventDetected = 0;

      status = CUSTOM_RANGING_SENSOR_GetDistance(CUSTOM_VL53L5CX, &Result);

      if (status == BSP_ERROR_NONE)
      {
        print_result(&Result);
      }
    }
    if (com_has_data())
    {
      handle_cmd(get_key());
    }
  }
}*/

/* USER CODE BEGIN code1 */
void TofSensorThread_Entry(ULONG thread_input)
{
    UINT      status;
    ULONG     actual_flags;
    uint32_t  Id;


    /* ----- One-Time Sensor Initialization ----- */
    CUSTOM_RANGING_SENSOR_ReadID(CUSTOM_VL53L5CX, &Id);
    CUSTOM_RANGING_SENSOR_GetCapabilities(CUSTOM_VL53L5CX, &Cap);

    Profile.RangingProfile = RS_PROFILE_4x4_CONTINUOUS;
    Profile.TimingBudget = TIMING_BUDGET;
    Profile.Frequency = RANGING_FREQUENCY;
    Profile.EnableAmbient = 0;
    Profile.EnableSignal = 0;

    CUSTOM_RANGING_SENSOR_ConfigProfile(CUSTOM_VL53L5CX, &Profile);
    status = CUSTOM_RANGING_SENSOR_Start(CUSTOM_VL53L5CX, RS_MODE_ASYNC_CONTINUOUS);

    if (status != BSP_ERROR_NONE)
    {
        printf("CRITICAL: RANGING_SENSOR_Start failed. Deleting this thread.\n");
        tx_thread_delete(tx_thread_identify()); // Gracefully exit instead of halting
        return;
    }

    /* ----- Main Event-Driven Loop ----- */
    while (1)
    {
        // This is the key difference: Block and wait efficiently.
        // The thread consumes 0% CPU while waiting here.
        tx_event_flags_get(&g_sensor_event_flags, SENSOR_DATA_READY_FLAG,
                           TX_AND_CLEAR, &actual_flags, TX_WAIT_FOREVER);

        // The ISR has woken us up!
        status = CUSTOM_RANGING_SENSOR_GetDistance(CUSTOM_VL53L5CX, &Result);

        if (status == BSP_ERROR_NONE)
        {
            // Here you would lock the mutex and copy data to the shared buffer
            // that the web server thread can access.
            print_result(&Result); // This is good for debugging
        }
    }
}

void CommandHandlerThread_Entry(ULONG thread_input)
{
    char received_key;
    UINT      status;
    ULONG     actual_flags;

    while (1)
    {
        // Assume get_key() is now a BLOCKING function.
        // It should wait internally until a character is available
        // (e.g., by waiting on a semaphore signaled by the UART RX ISR).
        // This call will not return until a key is pressed.

        received_key = get_key();

        // Once we get a key, we process it.
        handle_cmd(received_key);

        // This is the key difference: Block and wait efficiently.
        // The thread consumes 0% CPU while waiting here.
        tx_event_flags_get(&g_sensor_event_flags, SENSOR_DATA_READY_FLAG,
                           TX_AND_CLEAR, &actual_flags, TX_WAIT_FOREVER);

        // The ISR has woken us up!
        status = CUSTOM_RANGING_SENSOR_GetDistance(CUSTOM_VL53L5CX, &Result);

        if (status == BSP_ERROR_NONE)
           {
            // Here you would lock the mutex and copy data to the shared buffer
            // that the web server thread can access.
            print_result(&Result); // This is good for debugging
           }
    }
}

/* USER CODE END code1 */

/* USER CODE BEGIN EXTI_Callback */
/** is implemented in app_tof_pin_conf.c
  * @brief  EXTI line detection callback.
  * @param  GPIO_Pin: Specifies the port pin connected to the EXTI line.
  * @retval None
  */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  /* Check if the interrupt is from our sensor's GPIO pin.
   * This is important because this single callback is shared by ALL
   * external interrupts in your project.
   */
  if (GPIO_Pin == TOF_INT_Pin) // Mems_VLX_GPIO_Pin is the #define from main.h for PG5
 {
    /* This is the correct place to set the event flag.
     * This function is safe to call from within an ISR.
     */
    UINT status = tx_event_flags_set(&g_sensor_event_flags, SENSOR_DATA_READY_FLAG, TX_OR);

    /* Optional: Check status for debugging, though it rarely fails if the object is valid */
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
#endif /* USE_BARE_DRIVER */

static void print_result(RANGING_SENSOR_Result_t *Result)
{
  int8_t i;
  int8_t j;
  int8_t k;
  int8_t l;
  uint8_t zones_per_line;

  zones_per_line = ((Profile.RangingProfile == RS_PROFILE_8x8_AUTONOMOUS) ||
                    (Profile.RangingProfile == RS_PROFILE_8x8_CONTINUOUS)) ? 8 : 4;

  display_commands_banner();

  printf("Cell Format :\n\n");
  for (l = 0; l < RANGING_SENSOR_NB_TARGET_PER_ZONE; l++)
  {
    printf(" \033[38;5;10m%20s\033[0m : %20s\n", "Distance [mm]", "Status");
    if ((Profile.EnableAmbient != 0) || (Profile.EnableSignal != 0))
    {
      printf(" %20s : %20s\n", "Signal [kcps/spad]", "Ambient [kcps/spad]");
    }
  }

  printf("\n\n");

  for (j = 0; j < Result->NumberOfZones; j += zones_per_line)
  {
    for (i = 0; i < zones_per_line; i++) /* number of zones per line */
    {
      printf(" -----------------");
    }
    printf("\n");

    for (i = 0; i < zones_per_line; i++)
    {
      printf("|                 ");
    }
    printf("|\n");

    for (l = 0; l < RANGING_SENSOR_NB_TARGET_PER_ZONE; l++)
    {
      /* Print distance and status */
      for (k = (zones_per_line - 1); k >= 0; k--)
      {
        if (Result->ZoneResult[j + k].NumberOfTargets > 0)
        {
          if ((long)Result->ZoneResult[j + k].Distance[l] < 500)
          {
            printf("| \033[38;5;9m%5ld\033[0m  :  %5ld ",
                   (long)Result->ZoneResult[j + k].Distance[l],
                   (long)Result->ZoneResult[j + k].Status[l]);
          }
          else
          {
            printf("| \033[38;5;10m%5ld\033[0m  :  %5ld ",
                   (long)Result->ZoneResult[j + k].Distance[l],
                   (long)Result->ZoneResult[j + k].Status[l]);
          }
        }
        else
          printf("| %5s  :  %5s ", "X", "X");
      }
      printf("|\n");

      if ((Profile.EnableAmbient != 0) || (Profile.EnableSignal != 0))
      {
        /* Print Signal and Ambient */
        for (k = (zones_per_line - 1); k >= 0; k--)
        {
          if (Result->ZoneResult[j + k].NumberOfTargets > 0)
          {
            if (Profile.EnableSignal != 0)
            {
              printf("| %5ld  :  ", (long)Result->ZoneResult[j + k].Signal[l]);
            }
            else
              printf("| %5s  :  ", "X");

            if (Profile.EnableAmbient != 0)
            {
              printf("%5ld ", (long)Result->ZoneResult[j + k].Ambient[l]);
            }
            else
              printf("%5s ", "X");
          }
          else
            printf("| %5s  :  %5s ", "X", "X");
        }
        printf("|\n");
      }
    }
  }

  for (i = 0; i < zones_per_line; i++)
  {
    printf(" -----------------");
  }
  printf("\n");
}

static void toggle_resolution(void)
{
  CUSTOM_RANGING_SENSOR_Stop(CUSTOM_VL53L5CX);

  switch (Profile.RangingProfile)
  {
    case RS_PROFILE_4x4_AUTONOMOUS:
      Profile.RangingProfile = RS_PROFILE_8x8_AUTONOMOUS;
      break;

    case RS_PROFILE_4x4_CONTINUOUS:
      Profile.RangingProfile = RS_PROFILE_8x8_CONTINUOUS;
      break;

    case RS_PROFILE_8x8_AUTONOMOUS:
      Profile.RangingProfile = RS_PROFILE_4x4_AUTONOMOUS;
      break;

    case RS_PROFILE_8x8_CONTINUOUS:
      Profile.RangingProfile = RS_PROFILE_4x4_CONTINUOUS;
      break;

    default:
      break;
  }

  CUSTOM_RANGING_SENSOR_ConfigProfile(CUSTOM_VL53L5CX, &Profile);
  CUSTOM_RANGING_SENSOR_Start(CUSTOM_VL53L5CX, RS_MODE_ASYNC_CONTINUOUS);
}

static void toggle_signal_and_ambient(void)
{
  CUSTOM_RANGING_SENSOR_Stop(CUSTOM_VL53L5CX);

  Profile.EnableAmbient = (Profile.EnableAmbient) ? 0U : 1U;
  Profile.EnableSignal = (Profile.EnableSignal) ? 0U : 1U;

  CUSTOM_RANGING_SENSOR_ConfigProfile(CUSTOM_VL53L5CX, &Profile);
  CUSTOM_RANGING_SENSOR_Start(CUSTOM_VL53L5CX, RS_MODE_ASYNC_CONTINUOUS);
}

static void clear_screen(void)
{
  /* clear Screen : 27 is ESC command */
  printf("%c[2J", 27);
}

static void display_commands_banner(void)
{
  /* clear screen */
  printf("%c[2H", 27);

  printf("VL53L5CX Simple Ranging demo application\n");
#ifdef USE_BARE_DRIVER
  printf("Using direct calls to VL53L5CX bare driver API\n");
#endif
  printf("Interrupt driven mode\n");
  printf("----------------------------------------\n\n");

  printf("Use the following keys to control application\n");
  printf(" 'r' : change resolution\n");
  printf(" 's' : enable signal and ambient\n");
  printf(" 'c' : clear screen\n");
  printf("\n");
}

static void handle_cmd(uint8_t cmd)
{
  switch (cmd)
  {
    case 'r':
      toggle_resolution();
      clear_screen();
      break;

    case 's':
      toggle_signal_and_ambient();
      clear_screen();
      break;

    case 'c':
      clear_screen();
      break;

    default:
      break;
  }
}

static uint8_t get_key(void)
{

  // 1. Wait for the semaphore. This call will put the thread to sleep
  //    and will not return until the ISR calls tx_semaphore_put().
  //    The thread uses 0% CPU while sleeping here.
  tx_semaphore_get(&g_uart_rx_semaphore, TX_WAIT_FOREVER);


  return g_uart_received_char;
}

/*
static uint32_t com_has_data(void)
{
  return __HAL_UART_GET_FLAG(&hcom_uart[COM1], UART_FLAG_RXNE);;
}
*/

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
