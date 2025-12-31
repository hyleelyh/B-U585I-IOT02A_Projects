/**
  **********************************************************************************************************************
  * @file    webserver_sensors.c
  * @author  MCD Application Team
  * @brief   This file implements the web server sensors services
  **********************************************************************************************************************
  * @attention
  *
  * Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  **********************************************************************************************************************
  */

/* Includes ----------------------------------------------------------------------------------------------------------*/
#include "webserver_sensors.h"
#include "b_u585i_iot02a_env_sensors.h"

/* Private typedef ---------------------------------------------------------------------------------------------------*/
/* Private define ----------------------------------------------------------------------------------------------------*/
/* Private macro -----------------------------------------------------------------------------------------------------*/
/* Private variables -------------------------------------------------------------------------------------------------*/
/* Private function prototypes ---------------------------------------------------------------------------------------*/
//BSP_MOTION_SENSOR_Axes_t         axes;
/* Functions prototypes ----------------------------------------------------------------------------------------------*/

/**
  * @brief  Start temperature, pressure and humidity sensors acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_sensors_start(void)
{
  int   status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_ENV_SENSOR_DeInit(0);
  status |= BSP_ENV_SENSOR_DeInit(1);
  status |= BSP_MOTION_SENSOR_DeInit(0);
  status |= BSP_MOTION_SENSOR_DeInit(1);

  /* Start sensors */
  status |= webserver_press_sensor_start();
  status |= webserver_humid_sensor_start();
  status |= webserver_temp_sensor_start();
  status |= webserver_accel_sensor_start();
  status |= webserver_gyro_sensor_start();
  status |= webserver_magneto_sensor_start();

  return status;
}

/**
  * @brief  Start temperature sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_temp_sensor_start(void)
{
  float outputDataRate = 0;
  int   status         = BSP_ERROR_NONE;

  /* Initialize function */
  status |= BSP_ENV_SENSOR_Init(0, ENV_TEMPERATURE);

  /* Enable function */
  status |= BSP_ENV_SENSOR_Enable(0, ENV_TEMPERATURE);

  /* GetOutputDataRate and SetOutputDataRate functions */
/*  status |= BSP_ENV_SENSOR_SetOutputDataRate(0, ENV_TEMPERATURE, 12.5f);
  status |= BSP_ENV_SENSOR_GetOutputDataRate(0, ENV_TEMPERATURE, &outputDataRate);
  if (outputDataRate != 12.5f)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }*/

  /* GetOutputDataRate and SetOutputDataRate functions */
  status |= BSP_ENV_SENSOR_SetOutputDataRate(0, ENV_TEMPERATURE, 7.0f);
  status |= BSP_ENV_SENSOR_GetOutputDataRate(0, ENV_TEMPERATURE, &outputDataRate);
  if (outputDataRate != 7.0f)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }

  return status;
}

/**
  * @brief  Stop temperature sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_temp_sensor_stop(void)
{
  int status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_ENV_SENSOR_DeInit(0);

  return status;
}

/**
  * @brief  Read temperature sensor acquisition value.
  * @param  None
  * @retval BSP status
  */
int webserver_temp_sensor_read(float *value)
{
  int   status = BSP_ERROR_NONE;

  /* Get value function */
  status |= BSP_ENV_SENSOR_GetValue(0, ENV_TEMPERATURE, value);

  return status;
}

/**
  * @brief  Start pressure sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_press_sensor_start(void)
{
  float outputDataRate = 0;
  int   status         = BSP_ERROR_NONE;

  /* Initialize function */
  status |= BSP_ENV_SENSOR_Init(1, ENV_PRESSURE);

  /* Enable function */
  status |= BSP_ENV_SENSOR_Enable(1, ENV_PRESSURE);

  /* GetOutputDataRate and SetOutputDataRate functions */
/*  status |= BSP_ENV_SENSOR_SetOutputDataRate(1, ENV_PRESSURE, 75.0f);
  status |= BSP_ENV_SENSOR_GetOutputDataRate(1, ENV_PRESSURE, &outputDataRate);
  if (outputDataRate != 75.0f)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }*/

  /* GetOutputDataRate and SetOutputDataRate functions */
  status |= BSP_ENV_SENSOR_SetOutputDataRate(1, ENV_PRESSURE, 50.0f);
  status |= BSP_ENV_SENSOR_GetOutputDataRate(1, ENV_PRESSURE, &outputDataRate);
  if (outputDataRate != 50.0f)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }

  return status;
}

/**
  * @brief  Stop pressure sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_press_sensor_stop(void)
{
  int status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_ENV_SENSOR_DeInit(1);

  return status;
}

/**
  * @brief  Read pressure sensor acquisition value.
  * @param  None
  * @retval BSP status
  */
int webserver_press_sensor_read(float *value)
{
  int   status = BSP_ERROR_NONE;

  /* Get value function */
  status |= BSP_ENV_SENSOR_GetValue(1, ENV_PRESSURE, value);

  return status;
}

/**
  * @brief  Start humidity sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_humid_sensor_start(void)
{
  float outputDataRate = 0;
  int   status         = BSP_ERROR_NONE;

  /* Initialize function */
  status |= BSP_ENV_SENSOR_Init(0, ENV_HUMIDITY);

  /* Enable function */
  status |= BSP_ENV_SENSOR_Enable(0, ENV_HUMIDITY);

  /* GetOutputDataRate and SetOutputDataRate functions */
/*  status |= BSP_ENV_SENSOR_SetOutputDataRate(0, ENV_HUMIDITY, 12.5f);

  status |= BSP_ENV_SENSOR_GetOutputDataRate(0, ENV_HUMIDITY, &outputDataRate);
  if (outputDataRate != 12.5f)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }*/

  /* GetOutputDataRate and SetOutputDataRate functions */
  status |= BSP_ENV_SENSOR_SetOutputDataRate(0, ENV_HUMIDITY, 7.0f);
  status |= BSP_ENV_SENSOR_GetOutputDataRate(0, ENV_HUMIDITY, &outputDataRate);
  if (outputDataRate != 7.0f)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }

  return status;
}

/**
  * @brief  Stop humidity sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_humid_sensor_stop(void)
{
  int status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_ENV_SENSOR_DeInit(0);

  return status;
}

/**
  * @brief  Read humidity sensor acquisition value.
  * @param  None
  * @retval BSP status
  */
int webserver_humid_sensor_read(float *value)
{
  int   status = BSP_ERROR_NONE;

  /* Get value function */
  status |= BSP_ENV_SENSOR_GetValue(0, ENV_HUMIDITY, value);

  return status;
}

/**
  * @brief  Start Accelerator sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_accel_sensor_start(void)
{
  int32_t fullScale = 0;
  float outputDataRate = 0;
  int   status         = BSP_ERROR_NONE;

  /* Initialize function */
  status |= BSP_MOTION_SENSOR_Init(0, MOTION_ACCELERO | MOTION_GYRO);

  /* Enable function */
  status |= BSP_MOTION_SENSOR_Enable(0, MOTION_ACCELERO);

  /* GetFullScale and SetOutputDataRate functions */
  status |= BSP_MOTION_SENSOR_SetFullScale(0, MOTION_ACCELERO, 16);
  status |= BSP_MOTION_SENSOR_GetFullScale(0, MOTION_ACCELERO, &fullScale);
  if (fullScale != 16)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }

  /* GetFullScale and SetOutputDataRate functions */
/*  status |= BSP_MOTION_SENSOR_SetFullScale(0, MOTION_ACCELERO, 2);
  status |= BSP_MOTION_SENSOR_GetFullScale(0, MOTION_ACCELERO, &fullScale);
  if (fullScale != 2)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }*/

  /* GetOutputDataRate and SetOutputDataRate functions */
/*	status |= BSP_MOTION_SENSOR_SetOutputDataRate(0, MOTION_ACCELERO, 3333.0f); //3333.0f
	status |= BSP_MOTION_SENSOR_GetOutputDataRate(0, MOTION_ACCELERO, &outputDataRate);
	if (outputDataRate != 3333.0f) //6667.0f
	{
	  status |= BSP_ERROR_UNKNOWN_FAILURE;
	}*/

	/* GetOutputDataRate and SetOutputDataRate functions */
	status |= BSP_MOTION_SENSOR_SetOutputDataRate(0, MOTION_ACCELERO, 208.0f); //208.0f
	status |= BSP_MOTION_SENSOR_GetOutputDataRate(0, MOTION_ACCELERO, &outputDataRate);
	if (outputDataRate != 208.0f)
	{
	  status |= BSP_ERROR_UNKNOWN_FAILURE;
	}


  return status;
}

/**
  * @brief  Stop accelerator sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_accel_sensor_stop(void)
{
  int status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_MOTION_SENSOR_DeInit(0);

  return status;
}

/**
  * @brief  Read accelerator sensor acquisition value.
  * @param  None
  * @retval BSP status
  */
int webserver_accel_sensor_read(BSP_MOTION_SENSOR_Axes_t *axes)
{
  int   status = BSP_ERROR_NONE;

  /* Get value function */
  status |= BSP_MOTION_SENSOR_GetAxes(0, MOTION_ACCELERO, axes);

  return status;
}

/**
  * @brief  Start Gyro sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_gyro_sensor_start(void)
{
  int32_t fullScale = 0;
  float outputDataRate = 0;
  int   status         = BSP_ERROR_NONE;

  /* Initialize function */
//  status |= BSP_MOTION_SENSOR_Init(0, MOTION_GYRO); due to conflict, the initialization moved to Accelerometer

  /* Enable function */
  status |= BSP_MOTION_SENSOR_Enable(0, MOTION_GYRO);

  /* GetFullScale and SetOutputDataRate functions */
  status |= BSP_MOTION_SENSOR_SetFullScale(0, MOTION_GYRO, 2000);
  status |= BSP_MOTION_SENSOR_GetFullScale(0, MOTION_GYRO, &fullScale);
  if (fullScale != 2000)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }

  /* GetFullScale and SetOutputDataRate functions */
/*  status |= BSP_MOTION_SENSOR_SetFullScale(0, MOTION_GYRO, 500);
  status |= BSP_MOTION_SENSOR_GetFullScale(0, MOTION_GYRO, &fullScale);
  if (fullScale != 500)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }*/

  /* GetOutputDataRate and SetOutputDataRate functions */
/*	status |= BSP_MOTION_SENSOR_SetOutputDataRate(0, MOTION_GYRO, 3332.0f);
	status |= BSP_MOTION_SENSOR_GetOutputDataRate(0, MOTION_GYRO, &outputDataRate);
	if (outputDataRate != 3332.0f)
	{
	  status |= BSP_ERROR_UNKNOWN_FAILURE;
	}*/

	/* GetOutputDataRate and SetOutputDataRate functions */
	status |= BSP_MOTION_SENSOR_SetOutputDataRate(0, MOTION_GYRO, 208.0f);
	status |= BSP_MOTION_SENSOR_GetOutputDataRate(0, MOTION_GYRO, &outputDataRate);
	if (outputDataRate != 208.0f)
	{
	  status |= BSP_ERROR_UNKNOWN_FAILURE;
	}


  return status;
}

/**
  * @brief  Stop gyro sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_gyro_sensor_stop(void)
{
  int status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_MOTION_SENSOR_DeInit(0);

  return status;
}

/**
  * @brief  Read gyro sensor acquisition value.
  * @param  None
  * @retval BSP status
  */
int webserver_gyro_sensor_read(BSP_MOTION_SENSOR_Axes_t *axes)
{
  int   status = BSP_ERROR_NONE;

  /* Get value function */
  status |= BSP_MOTION_SENSOR_GetAxes(0, MOTION_GYRO, axes);

  return status;
}

/**
  * @brief  Start Magneto sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_magneto_sensor_start(void)
{
  int32_t fullScale = 0;
  float outputDataRate = 0;
  int   status         = BSP_ERROR_NONE;

  /* Initialize function */
  status |= BSP_MOTION_SENSOR_Init(1, MOTION_MAGNETO);

  /* Enable function */
  status |= BSP_MOTION_SENSOR_Enable(1, MOTION_MAGNETO);

  /* GetFullScale and SetOutputDataRate functions */
  status |= BSP_MOTION_SENSOR_GetFullScale(1, MOTION_MAGNETO, &fullScale);
  if (fullScale != 50)
  {
    status |= BSP_ERROR_UNKNOWN_FAILURE;
  }

  /* GetOutputDataRate and SetOutputDataRate functions */
/*	status |= BSP_MOTION_SENSOR_SetOutputDataRate(1, MOTION_MAGNETO, 80.0f);
	status |= BSP_MOTION_SENSOR_GetOutputDataRate(1, MOTION_MAGNETO, &outputDataRate);
	if (outputDataRate != 100.0f) //Set 80 get 100 ??
	{
	  status |= BSP_ERROR_UNKNOWN_FAILURE;
	}*/

	/* GetOutputDataRate and SetOutputDataRate functions */
	status |= BSP_MOTION_SENSOR_SetOutputDataRate(1, MOTION_MAGNETO, 20.0f);
	status |= BSP_MOTION_SENSOR_GetOutputDataRate(1, MOTION_MAGNETO, &outputDataRate);
	if (outputDataRate != 20.0f)
	{
	  status |= BSP_ERROR_UNKNOWN_FAILURE;
	}


  return status;
}

/**
  * @brief  Stop magneto sensor acquisition.
  * @param  None
  * @retval BSP status
  */
int webserver_magneto_sensor_stop(void)
{
  int status = BSP_ERROR_NONE;

  /* De-Initialize function */
  status |= BSP_MOTION_SENSOR_DeInit(1);

  return status;
}

/**
  * @brief  Read gyro sensor acquisition value.
  * @param  None
  * @retval BSP status
  */
int webserver_magneto_sensor_read(BSP_MOTION_SENSOR_Axes_t *axes)
{
  int   status = BSP_ERROR_NONE;

  /* Get value function */
  status |= BSP_MOTION_SENSOR_GetAxes(1, MOTION_MAGNETO, axes);

  return status;
}
