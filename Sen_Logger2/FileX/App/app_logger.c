/*
 * app_logger.c
 *
 *  Created on: Dec 22, 2025
 *      Author: julius
 */


#include "app_logger.h"
#include "app_threadx.h"
#include "fx_api.h"
#include "main.h"
#include <stdio.h>

/* --- External Handles --- */
extern FX_MEDIA      nor_flash_disk;     // Defined in app_filex.c (check name!)
extern RTC_HandleTypeDef hrtc;           // Defined in main.c
extern TX_BYTE_POOL  tx_app_byte_pool;   // Defined in app_azure_rtos.c

extern ToF_Data_t g_tof_data;			//Defined in app_netxduo.c

/* --- Thread Control --- */
TX_THREAD  logger_thread;
//#define LOGGER_STACK_SIZE  4096          // Large stack for sprintf + FileX overhead

/* --- The Safe Data Buffer --- */
/* We make this GLOBAL and ALIGNED so the DMA can access it safely.
   Do not put this inside the thread function! */
#if defined ( __GNUC__ )
//    __attribute__((aligned(32), section(".ram_dma")))
    char log_data_buffer[256];
#elif defined ( __ICCARM__ ) /* IAR */
    #pragma data_alignment=32
    #pragma location = "RAM" /* or the specific section name defined in .icf */
    char log_data_buffer[256];
#endif

/* --- File Object --- */
FX_FILE my_log_file;
FX_FILE html_file;


UINT App_Logger_Init(VOID *memory_ptr)
{
    UINT ret = TX_SUCCESS;
    VOID *stack_ptr;
    TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
    // 1. Allocate Stack Memory
    ret = tx_byte_allocate(byte_pool, (VOID **) &stack_ptr,
                           LOGGER_STACK_SIZE, TX_NO_WAIT);

    if (ret != TX_SUCCESS) {
    	printf("Logger thread allocate failed: 0x%02x\n", ret);
        Error_Handler(); // Memory full?
    }

    // 2. Create the Thread
    ret = tx_thread_create(&logger_thread, "Logger Thread",
                           logger_thread_entry, 0,
                           stack_ptr, LOGGER_STACK_SIZE,
                           LOGGER_PRIORITY, LOGGER_PRIORITY, // Priority (Lower than Web Server?)
                           TX_NO_TIME_SLICE, TX_DONT_START);

    if (ret != TX_SUCCESS) {
    	return TX_THREAD_ERROR;
    }

    return ret;
}

void logger_thread_entry(ULONG thread_input)
{
	int count = 0;
	UINT status;
    RTC_TimeTypeDef sTime;
    RTC_DateTypeDef sDate;
//    ULONG bytes_written;
    status = Create_Log_Page();
    if (status != TX_SUCCESS) {
        	printf("download page create error: 0x%02x\n", status);
    }
    /* Fake sensor data for now */
//    float temp_c = 25.5f;
//    float press_hpa = 1013.2f;

    /* Wait for FileX to be mounted by the Server Thread
       (Simple check: look if ID is non-zero) */
    /*while (nor_flash_disk.fx_media_id == 0)
    {
        tx_thread_sleep(100);
    }*/

    /* Safety wait */
    tx_thread_sleep(200);

    /* Main Loop */
    /* 3. Write to Flash */
    /* Note: In a real product, use a Mutex if Web Server also writes.
       For now, assuming Web Server is Read-Only is okay. */

    /* Try to delete. We ignore the error because if the file
       doesn't exist (first boot), FX_NOT_FOUND is returned, which is fine. */
    status = fx_file_delete(&nor_flash_disk, "SENSOR.CSV");
    /* Safety wait */
    tx_thread_sleep(200);
    // A. Open (or Create if missing)
    status |= fx_file_create(&nor_flash_disk, "SENSOR.CSV");
    // (Ignore 'Already Created' error)
    if (status == FX_SUCCESS) {
        fx_media_flush(&nor_flash_disk);
    }

    status = fx_file_open(&nor_flash_disk, &my_log_file, "SENSOR.CSV", FX_OPEN_FOR_WRITE);

    while(count < 10)
    {
        /* 1. Get Time */
        HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
        HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);

        /* 2. Format String into GLOBAL BUFFER (Safe for DMA) */
        // Format: YYYY-MM-DD HH:MM:SS, Temp, Pressure
        int len = sprintf(log_data_buffer, "%02d:%02d:%02d 20%02d-%02d-%02d, %.2f, %.2f, %.2f, %.2d, %.2d, %.2d, %.2d, %.2d, %.2d, %.2d, %.2d, %.2d\n",
        		sTime.Hours, sTime.Minutes, sTime.Seconds,
        		sDate.Date, sDate.Month, sDate.Year,
                          g_tof_data.temperature_c, g_tof_data.humidity_rh, g_tof_data.pressure_mbar,
                          g_tof_data.accel_x, g_tof_data.accel_y, g_tof_data.accel_z,
						  g_tof_data.gyro_x, g_tof_data.gyro_y, g_tof_data.gyro_z,
						  g_tof_data.magneto_x, g_tof_data.magneto_y, g_tof_data.magneto_z);

        if (len > 0)
        {

            if (status == FX_SUCCESS)
            {
                // B. Seek to End (Append)
                fx_file_seek(&my_log_file, 0xFFFFFFFF);

                // C. Write (DMA reads from log_data_buffer)
                fx_file_write(&my_log_file, log_data_buffer, len);
                count++;


            }
        }

        /* 4. Sleep for 1 minute (assuming 100 ticks per sec) */
        // tx_thread_sleep(60 * 100);
        tx_thread_sleep(500); // Test with 5 seconds first
    }
    // D. Close & Flush
    fx_file_close(&my_log_file);
    fx_media_flush(&nor_flash_disk);
}

UINT Create_Log_Page(void)
{
	//ULONG available_space_pre;
	//fx_file_delete(&nor_flash_disk, "LOG.HTML");
    char *html_content = "<html><body><h1>Sensor Log</h1><a href='SENSOR.CSV'>Download Data</a></body></html>";
    /* Wait for FileX to be mounted by the Server Thread
           (Simple check: look if ID is non-zero) */
        while (nor_flash_disk.fx_media_id == 0)
        {
            tx_thread_sleep(100);
        }

        /* Safety wait */
        tx_thread_sleep(200);
     //fx_media_space_available(&nor_flash_disk, &available_space_pre);
    /* Create log.html if it doesn't exist */
    if (fx_file_create(&nor_flash_disk, "LOG.HTML") == FX_SUCCESS)
    {
            fx_media_flush(&nor_flash_disk);
        if (fx_file_open(&nor_flash_disk, &html_file, "LOG.HTML", FX_OPEN_FOR_WRITE) == FX_SUCCESS)
        {
            fx_file_write(&html_file, html_content, strlen(html_content));
            fx_file_close(&html_file);
            fx_media_flush(&nor_flash_disk);
            return FX_SUCCESS;
        }else
        {
        	return FX_NOT_OPEN;
        }
    }else
    {
    	printf("It's OK if LOG.HTML already exists.\n");
    	return FX_ACCESS_ERROR;
    }
}

