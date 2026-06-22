/*==================================================================================================
 * Project : RTD AUTOSAR 4.9
 * Platform : CORTEXM
 * Peripheral : S32K3XX
 * Dependencies : none
 *
 * Autosar Version : 4.9.0
 * Autosar Revision : ASR_REL_4_9_REV_0000
 * Autosar Conf.Variant :
 * SW Version : 7.0.0
 * Build Version : S32K3_RTD_7_0_0_QLP03_D2512_ASR_REL_4_9_REV_0000_20251210
 *
 * Copyright 2020 - 2026 NXP
 *
 *   NXP Proprietary. This software is owned or controlled by NXP and may only be
 *   used strictly in accordance with the applicable license terms. By expressly
 *   accepting such terms or by downloading, installing, activating and/or otherwise
 *   using the software, you are agreeing that you have read, and that you agree to
 *   comply with and are bound by, such license terms. If you do not agree to be
 *   bound by the applicable license terms, then you may not retain, install,
 *   activate or otherwise use the software.
 ==================================================================================================*/

/**
 *   @file main.c
 *
 *   @addtogroup main_module main module documentation
 *   @{
 */

#ifdef __cplusplus
extern "C"{
#endif

/* Including necessary configuration files. */
#include "Mcal.h"
#include "Clock_Ip.h"
#include "OsIf.h"
#include "OsIf_Timer_System.h"
#include "Siul2_Port_Ip.h"
#include "Lpuart_Uart_Ip.h"
#include <string.h>

#define LPUART_INSTANCE 6

/* Welcome messages displayed at the console */
#define WELCOME_MSG_1 "Hello, This message is sent via Uart!\r\n"
#define WELCOME_MSG_2 "Have a nice day!\r\n"

/* Simple delay function */
void Simple_Delay(uint32 delay_count)
{
    volatile uint32 delay;
    for (delay = 0; delay < delay_count; delay++)
    {
        /* Simple delay loop */
    }
}

/**
 * @brief Send a string over UART byte by byte.
 * @param pMessage - pointer to the message buffer to send
 * @param length   - number of bytes to send
 */
void SendMessage(const uint8 *pMessage, uint32 length)
{
    uint32 index;
    uint32 bytesRemaining = 0U;

    for (index = 0U; index < length; index++)
    {
        /* Wait for driver to be ready before sending next byte */
        while (Lpuart_Uart_Ip_GetTransmitStatus(LPUART_INSTANCE, &bytesRemaining)
               == LPUART_UART_IP_STATUS_BUSY)
        {
            /* Busy wait */
        }

        /* Send one byte */
        Lpuart_Uart_Ip_SyncSend(LPUART_INSTANCE, &pMessage[index], 1U, 100000U);

        /* Wait for transmission to complete */
        while (Lpuart_Uart_Ip_GetTransmitStatus(LPUART_INSTANCE, &bytesRemaining)
               == LPUART_UART_IP_STATUS_BUSY)
        {
            /* Busy wait */
        }
    }
}

/*!
 \brief The main function for the project.
 \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
 */
int main(void)
{
    uint32 message_counter = 0;

    /* Initialize clock */
    Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);

    /* Initialize OS interface and timer */
    OsIf_Init(NULL_PTR);
    OsIf_Timer_System_Init();

    /* Initialize port pins */
    Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals,
                       g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

    /* Initialize UART */
    Lpuart_Uart_Ip_Init(LPUART_INSTANCE, &Lpuart_Uart_Ip_xHwConfigPB_6);

    /* Continuous transmission loop */
    while (1)
    {
        /* Send Message 1 */
        SendMessage((const uint8 *)WELCOME_MSG_1, (uint32)strlen(WELCOME_MSG_1));

        /* Send Message 2 */
        SendMessage((const uint8 *)WELCOME_MSG_2, (uint32)strlen(WELCOME_MSG_2));

        /* Increment counter */
        message_counter++;

        /* Add delay between message cycles (approximately 1 second at 240 MHz) */
        Simple_Delay(15000000);
    }

    return (0U);
}

#ifdef __cplusplus
}
#endif

/** @} */
