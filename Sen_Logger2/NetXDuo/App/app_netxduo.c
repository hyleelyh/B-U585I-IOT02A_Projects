/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_netxduo.c
  * @author  MCD Application Team
  * @brief   NetXDuo applicative file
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
#include "app_netxduo.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include   "app_azure_rtos.h"


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* Define the ThreadX , NetX and FileX object control blocks. */

/* Define Threadx global data structures. */
TX_THREAD    AppMainThread;
TX_THREAD    AppWebServerThread;
TX_SEMAPHORE Semaphore;  //DHCP IP Address


/* Global variables ---------------------------------------------------------*/
/* USER CODE BEGIN tofdata */
// Define the actual shared data structures
ToF_Data_t g_tof_data;
TX_MUTEX     g_tof_data_mutex;
TX_MUTEX     g_tof_bus_mutex;
/* USER CODE END tofdata */

/* Define NetX global data structures. */
NX_PACKET_POOL AppPool;
NX_PACKET_POOL WebServerPool;

NX_IP   IpInstance;
NX_DHCP DHCPClient;

ULONG IpAddress;
ULONG NetMask;

/* App memory pointer. */
UCHAR   *pointer;

NX_WEB_HTTP_SERVER HTTPServer;

/* Define FileX global data structures. */

/* the web server reads the web content from the uSD, a FX_MEDIA instance is required */
FX_MEDIA   nor_flash_disk;
BSP_OSPI_NOR_Info_t ospi_info;
UINT *media_memory;
UINT *tof_memory;
FX_FILE test_file;
/* Buffer for FileX FX_MEDIA sector cache. this should be 32-Bytes aligned to avoid
cache maintenance issues */
ALIGN_32BYTES (uint32_t DataBuffer[512]);
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
TX_THREAD LedThread;
extern TX_THREAD EnvThread;
extern TX_THREAD MotionThread;
extern TX_THREAD logger_thread;
void LedThread_Entry(ULONG thread_input);

/* WEB HTTP server thread entry */
static void  App_Main_Thread_Entry(ULONG thread_input);
static void  nx_server_thread_entry(ULONG thread_input);

/* DHCP state change notify callback */
static VOID ip_address_change_notify_callback(NX_IP *ip_instance, VOID *ptr);

/* Web Server callback when a new request from a web client is triggered */
static UINT webserver_request_notify_callback(NX_WEB_HTTP_SERVER *server_ptr, UINT request_type, CHAR *resource, NX_PACKET *packet_ptr);

static uint8_t nx_server_pool[SERVER_POOL_SIZE];
/* USER CODE END PFP */

/**
  * @brief  Application NetXDuo Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT MX_NetXDuo_Init(VOID *memory_ptr)
{
  UINT ret = NX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
   /* USER CODE BEGIN App_NetXDuo_MEM_POOL */
  //(void)byte_pool;
  /* USER CODE END App_NetXDuo_MEM_POOL */
  /* USER CODE BEGIN 0 */

  /* USER CODE END 0 */

  /* USER CODE BEGIN MX_NetXDuo_Init */
#if (USE_STATIC_ALLOCATION == 1)
  printf("\033[2H\033[2J");
  printf("Sen_log Application Started..\n");

  /* Initialize the NetX system. */
  nx_system_initialize();

  /* Allocate the memory for packet_pool.  */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer,  NX_PACKET_POOL_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Create the Packet pool to be used for packet allocation */
  ret = nx_packet_pool_create(&AppPool, "Main Packet Pool", PAYLOAD_SIZE, pointer, NX_PACKET_POOL_SIZE);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Allocate the server packet pool. */
  ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, SERVER_POOL_SIZE, TX_NO_WAIT);

  /* Check server packet pool memory allocation. */
  if (ret != NX_SUCCESS)
  {
    printf("Packed pool memory allocation failed : 0x%02x\n", ret);
    Error_Handler();
  }

  /* Create the server packet pool. */
  ret = nx_packet_pool_create(&WebServerPool, "HTTP Server Packet Pool", SERVER_PACKET_SIZE, nx_server_pool, SERVER_POOL_SIZE);

  /* Check for server pool creation status. */
  if (ret != NX_SUCCESS)
  {
    printf("Server pool creation failed : 0x%02x\n", ret);
    Error_Handler();
  }

  /* Allocate the memory for Ip_Instance */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer,   2 * DEFAULT_MEMORY_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Create the main NX_IP instance */
  ret = nx_ip_create(&IpInstance, "Main Ip instance", NULL_ADDRESS, NULL_ADDRESS, &AppPool, nx_driver_emw3080_entry,
                     pointer, 2 * DEFAULT_MEMORY_SIZE, DEFAULT_PRIORITY);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Allocate the memory for ARP */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, ARP_MEMORY_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Enable the ARP protocol and provide the ARP cache size for the IP instance */
  ret = nx_arp_enable(&IpInstance, (VOID *)pointer, ARP_MEMORY_SIZE);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Enable the ICMP */
  ret = nx_icmp_enable(&IpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Enable the UDP protocol required for  DHCP communication */
  ret = nx_udp_enable(&IpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Enable the TCP protocol */
  ret = nx_tcp_enable(&IpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Allocate the server stack. */
  ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, SERVER_STACK, TX_NO_WAIT);

  /* Check server stack memory allocation. */
  if (ret != NX_SUCCESS)
  {
    printf("Server stack memory allocation failed : 0x%02x\n", ret);
    Error_Handler();
  }

  /* Create the HTTP Server. */
  ret = nx_web_http_server_create(&HTTPServer, "WEB HTTP Server", &IpInstance, CONNECTION_PORT, &nor_flash_disk, pointer,
                                  SERVER_STACK, &WebServerPool, NX_NULL, webserver_request_notify_callback);

  if (ret != NX_SUCCESS)
  {
    printf("HTTP WEB Server creation failed: 0x%02x\n", ret);
    Error_Handler();
  }

  /* Allocate the main thread. */
  ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, 2 * DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

  /* Check main thread memory allocation. */
  if (ret != NX_SUCCESS)
  {
    printf("Main thread memory allocation failed : 0x%02x\n", ret);
    Error_Handler();
  }

  /* Create the main thread */
  ret = tx_thread_create(&AppMainThread, "App Main thread", App_Main_Thread_Entry, 0, pointer, 2 * DEFAULT_MEMORY_SIZE,
                         DEFAULT_MAIN_PRIORITY, DEFAULT_MAIN_PRIORITY, TX_NO_TIME_SLICE, TX_AUTO_START);

  if (ret != TX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Allocate the Web Server Thread stack. */
  ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, 2 * DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

  /* Check server thread memory allocation. */
  if (ret != NX_SUCCESS)
  {
    printf("Server thread memory allocation failed : 0x%02x\n", ret);
    Error_Handler();
  }

  /* create the Web Server Thread */
  ret = tx_thread_create(&AppWebServerThread, "App Web Server Thread", nx_server_thread_entry, 0, pointer, 2 * DEFAULT_MEMORY_SIZE,
                         DEFAULT_PRIORITY, DEFAULT_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START);

  if (ret != TX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* Allocate the LED thread stack. */
  ret = tx_byte_allocate(byte_pool, (VOID **) &pointer, DEFAULT_MEMORY_SIZE, TX_NO_WAIT);

  /* Check LED thread memory allocation. */
  if (ret != NX_SUCCESS)
  {
    printf("led thread allocation failed: 0x%02x\n", ret);
    Error_Handler();
  }

  /* create the LED control thread */
  ret = tx_thread_create(&LedThread, "LED control Thread", LedThread_Entry, 0, pointer, DEFAULT_MEMORY_SIZE,
                         TOGGLE_LED_PRIORITY, TOGGLE_LED_PRIORITY, TX_NO_TIME_SLICE, TX_DONT_START);

  if (ret != TX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }


    /* create the DHCP client */
  ret = nx_dhcp_create(&DHCPClient, &IpInstance, "DHCP Client");

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_ENABLED;
  }

  /* set DHCP notification callback  */
  tx_semaphore_create(&Semaphore, "App Semaphore", 0);
  //printf("sema = %u", semaret);
#endif
  /* USER CODE END MX_NetXDuo_Init */

  return ret;
}

/* USER CODE BEGIN 1 */
/**
* @brief  ip address change callback
* @param  ip_instance : NX_IP instance registered for this callback
* @param   ptr : VOID * optional data pointer
* @retval None
*/
static VOID ip_address_change_notify_callback(NX_IP *ip_instance, VOID *ptr)
{
  /* as soon as the IP address is ready, the semaphore is released to let the web server start */
  tx_semaphore_put(&Semaphore);
}


static VOID App_Main_Thread_Entry(ULONG thread_input)
{
  UINT ret;

  ret = nx_ip_address_change_notify(&IpInstance, ip_address_change_notify_callback, NULL);
  if (ret != NX_SUCCESS)
  {
    Error_Handler();
  }

  ret = nx_dhcp_start(&DHCPClient);
  if (ret != NX_SUCCESS)
  {
    Error_Handler();
  }

  /* wait until an IP address is ready */
  if(tx_semaphore_get(&Semaphore, TX_WAIT_FOREVER) != TX_SUCCESS)
  {
    Error_Handler();
  }
  /* get IP address */
  ret = nx_ip_address_get(&IpInstance, &IpAddress, &NetMask);

  PRINT_IP_ADDRESS(IpAddress);
//printf("address get!\n");
  if (ret != TX_SUCCESS)
  {
    Error_Handler();
  }
  /* the network is correctly initialized, start the web server thread */
  tx_thread_resume(&AppWebServerThread);

  /* this thread is not needed any more, we relinquish it */
  tx_thread_relinquish();

  return;
}
UINT webserver_request_notify_callback(NX_WEB_HTTP_SERVER *server_ptr, UINT request_type, CHAR *resource, NX_PACKET *packet_ptr)
{
  CHAR temp_string[30] = {'\0'};
  CHAR data[512] = {'\0'};
  UINT string_length;
  NX_PACKET *resp_packet_ptr;
  UINT status;
  ULONG resumptions;
  ULONG suspensions;
  ULONG idle_returns;
  ULONG non_idle_returns;
  ULONG total_bytes_sent;
  ULONG total_bytes_received;
  ULONG connections;
  ULONG disconnections;
  ULONG main_thread_count;
  ULONG server_thread_count;
  ULONG led_thread_count;
  CHAR *main_thread_name;
  CHAR *server_thread_name;
  CHAR *led_thread_name;

  /*
  * At each new request we toggle the green led, but in a real use case this callback can serve
  * to trigger more advanced tasks, like starting background threads or gather system info
  * and append them into the web page.
  */
  /* Get the requested data from packet */
  if (strcmp(resource, "/GetTXData") == 0)
  {
    /* Let HTTP server know the response has been sent. */
    tx_thread_performance_system_info_get(&resumptions, &suspensions, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &non_idle_returns, &idle_returns);

    sprintf (data, "%lu,%lu,%lu,%lu", resumptions, suspensions, idle_returns, non_idle_returns);
  }
  else if (strcmp(resource, "/GetNXData") == 0)
  {
    nx_tcp_info_get(&IpInstance, NULL, &total_bytes_sent, NULL, &total_bytes_received, NULL,  NULL, NULL, &connections, &disconnections, NULL, NULL);
    sprintf (data, "%lu,%lu,%lu,%lu",total_bytes_received, total_bytes_sent, connections, disconnections);
  }
    else if (strcmp(resource, "/GetNetInfo") == 0)
  {
   sprintf(data, "%lu.%lu.%lu.%lu,%d", (IpAddress >> 24) & 0xff, (IpAddress >> 16) & 0xff, (IpAddress >> 8) & 0xff, IpAddress& 0xff, CONNECTION_PORT);
  }

    else if (strcmp(resource, "/GetTxCount") == 0)
  {
    tx_thread_info_get(&AppMainThread, &main_thread_name, NULL, &main_thread_count, NULL, NULL, NULL, NULL, NULL);
    tx_thread_info_get(&AppWebServerThread, &server_thread_name, NULL, &server_thread_count, NULL, NULL, NULL, NULL, NULL);
    tx_thread_info_get(&LedThread, &led_thread_name, NULL, &led_thread_count, NULL, NULL, NULL, NULL, NULL);
    sprintf (data, "%s,%lu ,%s,%lu,%s,%lu", main_thread_name, main_thread_count, server_thread_name, server_thread_count, led_thread_name, led_thread_count);

  }
    else if (strcmp(resource, "/GetNXPacket") == 0)
  {
    sprintf (data, "%lu", AppPool.nx_packet_pool_available);
  }
    else if (strcmp(resource, "/GetNXPacketlen") == 0)
  {
    sprintf (data, "%lu", (AppPool.nx_packet_pool_available_list)->nx_packet_length );
  }
  else if (strcmp(resource, "/LedOn") == 0)
  {
    printf(" Toggling Green Led On \n");
    tx_thread_resume(&LedThread);
  }
  else if (strcmp(resource, "/LedOff") == 0)
  {
    printf(" Toggling Green Led Off \n");
    HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_SET);
    tx_thread_suspend(&LedThread);
  }
  else if (strcmp(resource, "/get_tof_data.json") == 0)
  {
	// --- WE HANDLE THIS REQUEST MANUALLY ---
	//tx_thread_resume(&TofThread);
	// A static buffer is required. NetXDuo will read from this memory.
	static char json_buffer[1024];
	UINT json_len;
	//char* webdata = "<Html>...</Html>";
	// Acquire the mutex to safely access the shared data.

	if (tx_mutex_get(&g_tof_data_mutex, 100) == TX_SUCCESS)
	{
	  // --- START OF CRITICAL SECTION ---

	  // We don't need a local copy here because we'll format the JSON
	  // while the mutex is held. For a fast operation like this, it's acceptable.
	  // The "lock, copy, unlock" pattern is more for very long operations.

	  // Format the JSON string directly into our static buffer
	  char* p = json_buffer;
	  int len = 0;
	  size_t max_len = sizeof(json_buffer);
	  // 1. Start JSON, Timestamp, Frame Count, Start Distances Array
	  len += snprintf(p + len, max_len - len, "{\"timestamp\":%lu,\"frame_count\":%lu,\"distances\":[", g_tof_data.timestamp, g_tof_data.frame_count);
	  //printf("time = %lu\n", g_tof_data.timestamp);
	  // 2. Loop for ToF Distances
	  for (int i = 0; i < 64; i++) {
		len += snprintf(p + len, max_len - len, "%u%s", g_tof_data.distance_mm[i], (i < 63) ? "," : "");
		//printf("data = %u\n", g_tof_data.distance_mm[i]);
	  }
	  // 3. Close Distances Array and start Environment Section
	  // Note: We use %.2f to limit floats to 2 decimal places
	  len += snprintf(p + len, max_len - len,
			  "],\"env\":{\"temp\":%.2f,\"hum\":%.2f,\"press\":%.2f},",
			                        g_tof_data.temperature_c,
			                        g_tof_data.humidity_rh,
			                        g_tof_data.pressure_mbar);
      // 4. Add Motion Section (Accel, Gyro, Magneto) and Close JSON
      // Note: We use %d for int16_t types
      len += snprintf(p + len, max_len - len,
                      "\"motion\":{"
                      "\"accel\":{\"x\":%d,\"y\":%d,\"z\":%d},"
                      "\"gyro\":{\"x\":%d,\"y\":%d,\"z\":%d},"
                      "\"mag\":{\"x\":%d,\"y\":%d,\"z\":%d}"
                      "}}", // Closing braces for 'mag', 'motion', and the root object
                      g_tof_data.accel_x, g_tof_data.accel_y, g_tof_data.accel_z,
                      g_tof_data.gyro_x, g_tof_data.gyro_y, g_tof_data.gyro_z,
                      g_tof_data.magneto_x, g_tof_data.magneto_y, g_tof_data.magneto_z);
	  json_len = len;

	  // --- END OF CRITICAL SECTION ---
	  tx_mutex_put(&g_tof_data_mutex);
	}
	else
	{
	  // Could not get the mutex. Send an error message.
	  json_len = snprintf(json_buffer, sizeof(json_buffer), "{\"error\":\"Mutex timeout\"}");
	}

    // 1. Allocate a packet for our response from the server's packet pool.
    status = nx_packet_allocate(server_ptr->nx_web_http_server_packet_pool_ptr, &resp_packet_ptr,
                                NX_TCP_PACKET, NX_WAIT_FOREVER);
    if (status != NX_SUCCESS) {
        // If we can't get a packet, we can't send a response.
       return(NX_WEB_HTTP_CALLBACK_COMPLETED);
    }
    // 2. Build the HTTP header, including the crucial Content-Length.
    char header_buf[200];
    int header_len = snprintf(header_buf, sizeof(header_buf),
                              "HTTP/1.1 200 OK\r\n"
                              "Content-Type: application/json\r\n"
                              "Content-Length: %u\r\n"
                              "Connection: close\r\n\r\n", json_len);
    //status = nx_web_http_server_callback_generate_response_header(server_ptr,
    //		&resp_packet_ptr, NX_WEB_HTTP_STATUS_OK, strlen(webdata), "text/html", NX_NULL);


    // 3. Append the HTTP header to our response packet.
    nx_packet_data_append(resp_packet_ptr, header_buf, header_len,
                          server_ptr->nx_web_http_server_packet_pool_ptr, NX_WAIT_FOREVER);
    if (status == NX_SUCCESS)
    {

    // 4. Append the JSON payload (the body) to the same packet.
    nx_packet_data_append(resp_packet_ptr, json_buffer, json_len,
                          server_ptr->nx_web_http_server_packet_pool_ptr, NX_WAIT_FOREVER);

    // 5. Send the fully constructed packet back to the client.
    // The server takes ownership of the packet after this call.
    status = nx_web_http_server_callback_packet_send(server_ptr, resp_packet_ptr);
    if (status != NX_SUCCESS)
    	{
        	// If the send fails, we must release the packet we allocated.
        	nx_packet_release(resp_packet_ptr);
    	}
    }
    //tx_thread_suspend(&TofThread);
    return(NX_WEB_HTTP_CALLBACK_COMPLETED); //Call back complete for json data
  }
  else
  {
    return NX_SUCCESS;
  }
  /* Derive the client request type from the client request. */
  nx_web_http_server_type_get(server_ptr, server_ptr -> nx_web_http_server_request_resource, temp_string, &string_length);

  /* Null terminate the string. */
  temp_string[string_length] = '\0';

  /* Now build a response header with server status is OK and no additional header info. */
  status = nx_web_http_server_callback_generate_response_header(server_ptr, &resp_packet_ptr, NX_WEB_HTTP_STATUS_OK,
                                                                strlen(data), temp_string, NX_NULL);

  status = _nxe_packet_data_append(resp_packet_ptr, data, strlen(data), server_ptr->nx_web_http_server_packet_pool_ptr, NX_WAIT_FOREVER);
  /* Now send the packet! */

  status = nx_web_http_server_callback_packet_send(server_ptr, resp_packet_ptr);
  if (status != NX_SUCCESS)
  {
    nx_packet_release(resp_packet_ptr);
    return status;
  }
  //printf("-\n");
  return(NX_WEB_HTTP_CALLBACK_COMPLETED);
}

/**
* @brief  Application thread for HTTP web server
* @param  thread_input : thread input
* @retval None
*/

static NX_WEB_HTTP_SERVER_MIME_MAP my_mime_maps[] =
{
  {"css", "text/css"},
  {"svg", "image/svg+xml"},
  {"png", "image/png"},
  {"jpg", "image/jpg"},
  {"csv", "text/csv"}
};

void nx_server_thread_entry(ULONG thread_input)
{
  /* HTTP WEB SERVER THREAD Entry */
  UINT    status;
//  ULONG available_space_pre;
  NX_PARAMETER_NOT_USED(thread_input);

  /* Open the OCTO-SPI NOR Flash disk driver.  */
  status = fx_media_open(&nor_flash_disk, "FX_LX_NOR_DISK", fx_stm32_levelx_nor_driver,(VOID*)LX_NOR_OSPI_DRIVER_ID , (VOID *) media_memory, DEFAULT_MEDIA_BUF_LENGTH);
  /* 1. Attempt to Open the Media */
  /*status = fx_media_open(&nor_flash_disk,
                         "FX_LX_NOR_DISK",
                         fx_stm32_levelx_nor_driver,
                         (VOID*)LX_NOR_OSPI_DRIVER_ID,
                         (VOID*)media_memory,
                         DEFAULT_MEDIA_BUF_LENGTH);*/

  /* 2. If Open Fails (e.g., Chip is erased/blank), Perform Format */
  if (status != FX_SUCCESS)
  {
      printf("Media Open Failed (0x%02X). Formatting NOR Flash...\n", status);

      /* Define total sectors based on 64MB Flash / 512B Sector */
      /* 64MB = 67,108,864 bytes. 67108864 / 512 = 131072. */
      /* We use a slightly smaller number to be safe with LevelX overhead */
      ULONG total_sectors = 130000;

      status = fx_media_format(&nor_flash_disk,
                               fx_stm32_levelx_nor_driver,    // Driver Entry
                               (VOID*)LX_NOR_OSPI_DRIVER_ID,  // Driver Info
                               (VOID*)media_memory,           // Buffer (Aligned!)
                               DEFAULT_MEDIA_BUF_LENGTH,      // Buffer Size
                               "FX_LX_NOR_DISK",              // Volume Name
                               1,                             // Number of FATs
                               32,                            // Directory Entries
                               0,                             // Hidden Sectors
                               total_sectors,                 // Total Sectors (Crucial!)
                               512,                           // Bytes per Sector
                               1,                             // Sectors per Cluster
                               1,                             // Heads
                               1);                            // Sectors per Track

      if (status == FX_SUCCESS)
      {
          printf("Format Success. Re-opening...\n");

          /* 3. Re-Open after Format */
          status = fx_media_open(&nor_flash_disk,
                                 "FX_LX_NOR_DISK",
                                 fx_stm32_levelx_nor_driver,
                                 (VOID*)LX_NOR_OSPI_DRIVER_ID,
                                 (VOID*)media_memory,
                                 DEFAULT_MEDIA_BUF_LENGTH);

           if (status != FX_SUCCESS) {
               printf("Re-Open Failed: 0x%02X\n", status);
               Error_Handler();
           }else
           {
        	   printf("Media Opened Successfully after formating.\n");
           }
      }
      else
      {
          printf("Format Failed! Error: 0x%02X\n", status);
          Error_Handler();
      }
  }
  else
  {
      printf("Media Opened Successfully.\n");
  }
  Deploy_Web_Content();

  /* Temporary Write Test BEGIN*/
/*
  status = fx_media_space_available(&nor_flash_disk, &available_space_pre);

  // 1. Try to create a new file named "TEST.TXT"
  status = fx_file_create(&nor_flash_disk, "TEST.TXT");

  // 2. Check if it already exists (FX_ALREADY_CREATED is fine, others are bad)
  if (status != FX_SUCCESS && status != FX_ALREADY_CREATED) {
      printf("Error: Cannot create file. Status: 0x%02X\r\n", status);
      // If Status is FX_NO_MORE_SPACE (0x09), the pre-flashed image is full.
  } else {
	  //fx_media_flush(&nor_flash_disk);
      // 3. Open and Write
      if (fx_file_open(&nor_flash_disk, &test_file, "TEST.TXT", FX_OPEN_FOR_WRITE) == FX_SUCCESS) {
          fx_file_write(&test_file, "WriteTest", 9);
          fx_file_close(&test_file);
          printf("Success: File System is Writable.\r\n");
      }
  }*/
  /* Temporary Write Test END*/

  status = nx_web_http_server_mime_maps_additional_set(&HTTPServer,&my_mime_maps[0], 5);

  /* Start the WEB HTTP Server. */
  status = nx_web_http_server_start(&HTTPServer);

  /* Check the WEB HTTP Server starting status. */
  if (status != NX_SUCCESS)
  {
    /* Print HTTP WEB Server starting error. */
    printf("HTTP WEB Server Starting Failed, error: 0x%02x\n", status);
    /* Error, call error handler.*/
    Error_Handler();
  }
  else
  {
    /* Print HTTP WEB Server Starting success. */
    printf("HTTP WEB Server successfully started.\n");
    /* LED_GREEN On. */
  }
  //printf("nx_server passing\n");
  tx_thread_resume(&TofThread);
  tx_thread_resume(&EnvThread);
  tx_thread_resume(&MotionThread);
  tx_thread_resume(&logger_thread);
}

void LedThread_Entry(ULONG thread_input)
{
  (void) thread_input;
  /* Infinite loop */
  while (1)
  {
    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
    /* Delay for 500ms (App_Delay is used to avoid context change). */
    tx_thread_sleep(50);
  }
}
/* USER CODE END 1 */
