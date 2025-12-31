/*
 * app_logger.h
 *
 *  Created on: Dec 22, 2025
 *      Author: julius
 */

#ifndef APP_APP_LOGGER_H_
#define APP_APP_LOGGER_H_

#include "tx_port.h"

UINT App_Logger_Init(VOID *memory_ptr);
void logger_thread_entry(ULONG thread_input); // Prototype
UINT Create_Log_Page(void);

#endif /* APP_APP_LOGGER_H_ */
