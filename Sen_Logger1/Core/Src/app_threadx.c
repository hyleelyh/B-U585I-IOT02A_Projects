/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
    * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_threadx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_logger.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
TX_THREAD EnvThread;
TX_THREAD MotionThread;
//TX_THREAD logger_thread;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
extern TX_BYTE_POOL  tx_app_byte_pool;   // Defined in app_azure_rtos.c
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief  Application ThreadX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT App_ThreadX_Init(VOID *memory_ptr)
{
  UINT ret = TX_SUCCESS;
  /* USER CODE BEGIN App_ThreadX_MEM_POOL */

  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
// Initialize the peripherals and the TOF components
  // Create the mutex for protecting our shared ToF data. Moved from app_netxduo.c
  if (tx_mutex_create(&g_tof_data_mutex, "ToF Data Mutex", TX_NO_INHERIT) != TX_SUCCESS)
  {
    // Handle error
    return NX_FALSE;
  }
  // Create the mutex for protecting our shared I2C bus. Moved from app_netxduo.c
  if (tx_mutex_create(&g_tof_bus_mutex, "ToF Bus Mutex", TX_NO_INHERIT) != TX_SUCCESS)
  {
    // Handle error
    return NX_FALSE;
  }
// Allocate the TOF thread stack. JL
  ret = tx_byte_allocate(byte_pool, (VOID **) &tof_memory, 2 * DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

// Check TOF thread memory allocation.
if (ret != TX_SUCCESS)
{
	printf("Tof thread allocation failed: 0x%02x\n", ret);
	Error_Handler();
}

  /* USER CODE END App_ThreadX_MEM_POOL */
  /* USER CODE BEGIN App_ThreadX_Init */

//  create the TOF control thread
	ret = tx_thread_create(&TofThread, "TOF control Thread", TofSensorThread_Entry, 0, tof_memory, 2 * DEFAULT_MEMORY_SIZE,
				   TOF_PRIORITY, TOF_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START);

if (ret != TX_SUCCESS)
{
	return TX_THREAD_ERROR;
}
	//sensor initializing
	ret = webserver_sensors_start();
	if (ret != TX_SUCCESS)
	{
		printf("Sensor initialization failed: 0x%02x\n", ret);
		Error_Handler();
	}
	//memory allocate for env sensor
	ret = tx_byte_allocate(byte_pool, (VOID **) &tof_memory, DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

// Check Env Sensor thread memory allocation.
if (ret != TX_SUCCESS)
{
	printf("Env Sensor thread allocation failed: 0x%02x\n", ret);
	Error_Handler();
}

//  create the Env Sensor control thread
	ret = tx_thread_create(&EnvThread, "Env Sensor Thread", EnvSensorThread_Entry, 0, tof_memory, DEFAULT_MEMORY_SIZE,
				   TOF_PRIORITY, TOF_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START);

if (ret != TX_SUCCESS)
{
	return TX_THREAD_ERROR;
}

//memory allocate for motion sensor
ret = tx_byte_allocate(byte_pool, (VOID **) &tof_memory, DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

// Check motion Sensor thread memory allocation.
if (ret != TX_SUCCESS)
{
printf("Motion Sensor thread allocation failed: 0x%02x\n", ret);
Error_Handler();
}

//  create the Env Sensor control thread
ret = tx_thread_create(&MotionThread, "Motion Sensor Thread", MotionSensorThread_Entry, 0, tof_memory, DEFAULT_MEMORY_SIZE,
			   TOF_PRIORITY, TOF_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START);

if (ret != TX_SUCCESS)
{
return TX_THREAD_ERROR;
}



  /* USER CODE END App_ThreadX_Init */

  return ret;
}

  /**
  * @brief  Function that implements the kernel's initialization.
  * @param  None
  * @retval None
  */
void MX_ThreadX_Init(void)
{
  /* USER CODE BEGIN Before_Kernel_Start */

  /* USER CODE END Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN Kernel_Start_Error */

  /* USER CODE END Kernel_Start_Error */
}

/* USER CODE BEGIN 1 */



// ENV sensors thread
void EnvSensorThread_Entry(ULONG thread_input)
{
    UINT      		status = 0;
    float            valueT;
    float            valueH;
    float            valueP;
    /* ----- Main Event-Driven Loop ----- */
    while (1)
    {

        if (tx_mutex_get(&g_tof_bus_mutex, 100) == TX_SUCCESS){

        // 2. Get the ranging data from the sensor.
        // The ISR has woken us up!
        status |= webserver_temp_sensor_read(&valueT);
        status |= webserver_press_sensor_read(&valueP);
        status |= webserver_humid_sensor_read(&valueH);
        //printf("result = %lu\n", Result.ZoneResult[0].Distance[0]);

        if (status != BSP_ERROR_NONE)
			{
				printf("Env Sensor get data error! Retrying on next interrupt.\n");
				// Do NOT lock up. Simply skip this frame and wait for the next interrupt.
				continue;
			}
        tx_mutex_put(&g_tof_bus_mutex);
        }
        // 3. Acquire the mutex to get exclusive access to the shared data.
        if (tx_mutex_get(&g_tof_data_mutex, 100) == TX_SUCCESS)
        {
          // --- CRITICAL SECTION START ---

          // 4. Copy the freshly read data into the global shared structure.
          // Example: memcpy(g_tof_data.distance_mm, RangingData.distance_mm, sizeof(g_tof_data.distance_mm));
        	g_tof_data.temperature_c = valueT;
        	g_tof_data.humidity_rh   = valueH;
        	g_tof_data.pressure_mbar = valueP;

          // --- CRITICAL SECTION END ---

          // 5. Release the mutex so the web server thread can access the data.
          tx_mutex_put(&g_tof_data_mutex);
          tx_thread_sleep(100); // Read every 100ms
        }
    }
}

//Motion Sensors thread
void MotionSensorThread_Entry(ULONG thread_input)
{
    UINT      		status = 0;
    BSP_MOTION_SENSOR_Axes_t           valueAccel;
    BSP_MOTION_SENSOR_Axes_t           valueGyro;
    BSP_MOTION_SENSOR_Axes_t           valueMagneto;
    /* ----- Main Event-Driven Loop ----- */
    while (1)
    {

        if (tx_mutex_get(&g_tof_bus_mutex, 100) == TX_SUCCESS){

        // 2. Get the ranging data from the sensor.
        // The ISR has woken us up!
        status |= webserver_accel_sensor_read(&valueAccel);
        status |= webserver_gyro_sensor_read(&valueGyro);
        status |= webserver_magneto_sensor_read(&valueMagneto);
        //printf("result = %lu\n", Result.ZoneResult[0].Distance[0]);

        if (status != BSP_ERROR_NONE)
			{
				printf("Motion Sensor get data error! Retrying on next interrupt.\n");
				// Do NOT lock up. Simply skip this frame and wait for the next interrupt.
				continue;
			}
        tx_mutex_put(&g_tof_bus_mutex);
        }
        // 3. Acquire the mutex to get exclusive access to the shared data.
        if (tx_mutex_get(&g_tof_data_mutex, 100) == TX_SUCCESS)
        {
          // --- CRITICAL SECTION START ---

          // 4. Copy the freshly read data into the global shared structure.
          // Example: memcpy(g_tof_data.distance_mm, RangingData.distance_mm, sizeof(g_tof_data.distance_mm));
        	g_tof_data.accel_x   = valueAccel.xval;
        	g_tof_data.accel_y   = valueAccel.yval;
        	g_tof_data.accel_z   = valueAccel.zval;

        	g_tof_data.gyro_x    = valueGyro.xval;
        	g_tof_data.gyro_y    = valueGyro.yval;
        	g_tof_data.gyro_z    = valueGyro.zval;

        	g_tof_data.magneto_x = valueMagneto.xval;
        	g_tof_data.magneto_y = valueMagneto.yval;
        	g_tof_data.magneto_z = valueMagneto.zval;
          // --- CRITICAL SECTION END ---

          // 5. Release the mutex so the web server thread can access the data.
          tx_mutex_put(&g_tof_data_mutex);
          tx_thread_sleep(100); // Read every 100ms
        }
    }
}
/* USER CODE END 1 */
