/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_filex.c
  * @author  MCD Application Team
  * @brief   FileX applicative file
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
#include "app_filex.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include   "app_azure_rtos.h"
#include "web_resources.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
extern char log_data_buffer[]; // Reuse the one from Logger (SRAM1 Aligned)
FX_FILE my_file;
extern FX_MEDIA   nor_flash_disk;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief  Application FileX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
*/
UINT MX_FileX_Init(VOID *memory_ptr)
{
  UINT ret = FX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;

  /* USER CODE BEGIN MX_FileX_MEM_POOL */

  /* USER CODE END MX_FileX_MEM_POOL */

/* USER CODE BEGIN MX_FileX_Init */
#if (USE_STATIC_ALLOCATION == 1)
  /* Allocate memory for the media cache */
  ret = tx_byte_allocate(byte_pool, (VOID**) &media_memory, DEFAULT_MEDIA_BUF_LENGTH, TX_NO_WAIT);

  if (ret != FX_SUCCESS)
  {
    /* Failed at allocating memory */
    Error_Handler();
  }
#endif
/* USER CODE END MX_FileX_Init */

/* Initialize FileX.  */
  fx_system_initialize();

/* USER CODE BEGIN MX_FileX_Init 1*/

/* USER CODE END MX_FileX_Init 1*/

  return ret;
}

/* USER CODE BEGIN 1 */
/* Helper to parse paths like "css/style.css" */
/* FileX needs us to create the directory first, or we can use a helper logic */
/* For simplicity, this example assumes flat files or that you manually create dirs.
   To automate "mkdir -p", we need a string parser. */

/* Temporary aligned buffer for writing chunks */
/* Reuse your log buffer or define a local one if stack permits (it doesn't!) */
void Deploy_Web_Content(void)
{

    UINT status;
    int i;

    printf("Starting Web Content Provisioning...\n");
    fx_directory_create(&nor_flash_disk, "assets");
    fx_directory_create(&nor_flash_disk, "assets/css");
    for (i = 0; i < WEB_FILE_COUNT; i++)
    {
        const char* path = web_files[i].path;
        const uint8_t* data_source = web_files[i].data;
        uint32_t remaining = web_files[i].length;
        uint32_t offset = 0;

        /* --------------------------------------------------------- */
        /* STEP 1: CHECK EXISTENCE (The "Behavior A" Logic)          */
        /* --------------------------------------------------------- */

        /* Try to open for READ. This verifies it exists and is valid. */
        status = fx_file_open(&nor_flash_disk, &my_file, (CHAR*)path, FX_OPEN_FOR_READ);

        if (status == FX_SUCCESS)
        {
            /* IT EXISTS! Do nothing. */
            printf("  [SKIP] %s (Already exists)\n", path);
            fx_file_close(&my_file);
            continue; /* Jump to the next file in the loop */
        }

        /* 1. Create the File */
        /* Note: If 'path' contains folders (css/style.css), ensure directories exist!
           Simple fix: Use flat structure for now or add directory creation logic. */
        status = fx_file_create(&nor_flash_disk, (CHAR*)path);

        if (status == FX_SUCCESS || status == FX_ALREADY_CREATED)
        {
            status = fx_file_open(&nor_flash_disk, &my_file, (CHAR*)path, FX_OPEN_FOR_WRITE);

            if (status == FX_SUCCESS)
            {
                /* 2. Write in Chunks (DMA Safe) */
                /* We assume log_data_buffer is 256 bytes. */
                while (remaining > 0)
                {
                    uint32_t chunk = (remaining > 256) ? 256 : remaining;

                    // A. Copy from Internal Flash (Code) to SRAM1 (Buffer)
                    memcpy(log_data_buffer, &data_source[offset], chunk);

                    // B. DMA Write from SRAM1 to External Flash
                    fx_file_write(&my_file, log_data_buffer, chunk);

                    remaining -= chunk;
                    offset += chunk;
                }

                fx_file_close(&my_file);
                printf("  [OK] %s (%lu bytes)\n", path, web_files[i].length);
            }
            else {
                printf("  [ERR] Open Failed: %s\n", path);
            }
        }
        else {
             /* If error is FX_NOT_FOUND (0x04), it usually means the Directory is missing. */
             printf("  [ERR] Create Failed: %s (Check directories!)\n", path);
        }
    }

    fx_media_flush(&nor_flash_disk);
    printf("Provisioning Complete.\n");
}
/* USER CODE END 1 */
