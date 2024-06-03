/*
 * Copyright 2020, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

#include "fsl_debug_console.h"
#include "lvgl_support.h"
#include "board.h"
#include "app.h"

#include "fsl_inputmux.h"
#include "fsl_dma.h"
#include "fsl_gpio.h"

#include "lvgl.h"
#include "gui_guider.h"
#include "events_init.h"
#include "custom.h"
#include "ui_Aircon.h"
#include "lvgl_demo_utils.h"

#include "vit_proc.h"

#include "RGB.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
static volatile bool s_lvgl_initialized = false;
lv_ui guider_ui;

EventGroupHandle_t GPH_Process = NULL;
extern VIT_Aircon_Command_t aircon_cmd;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
void print_cb(lv_log_level_t level, const char * buf);

#if LV_USE_LOG
void print_cb(lv_log_level_t level, const char * buf)
{
    LV_UNUSED(level);

    PRINTF("\r%s\n", buf);
}
#endif

static void Graphics_Process (void *pvParameters)
{
    EventBits_t event_bits;
    RGB_LED_Init();

    /* Startup LED animation */
        for(int i = 0; i < 5; i++)
            {
        		RGB_LED_On(kRGB_BLUE);
                vTaskDelay(pdMS_TO_TICKS(50));
                RGB_LED_Off(kRGB_BLUE);
                vTaskDelay(pdMS_TO_TICKS(50));

            }

    for(;;)
    {
        event_bits = xEventGroupWaitBits(GPH_Process, VIT_WW_DETECT | VIT_CMD_DETECT, pdTRUE, pdFALSE, portMAX_DELAY);

        /* Turn on LEDs on WW detection */
		if((event_bits & VIT_WW_DETECT) == VIT_WW_DETECT)
		{
			RGB_LED_On(kRGB_BLUE);
		}

        if((event_bits & VIT_CMD_DETECT) == VIT_CMD_DETECT)
        {
            if (s_lvgl_initialized)
            {
                ui_aircon_process_command(get_cmd_id_value());
            }

            /* Turn off LEDs on command detection */
			RGB_LED_Off(kRGB_BLUE);
        }
    }
}


static void Lvgl_Task(void *param)
{
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();

#if LV_USE_LOG
    lv_log_register_print_cb(print_cb);
#endif

    LV_LOG("lvgl guider demo started\r\n");

    s_lvgl_initialized = true;

    setup_ui(&guider_ui);
    events_init(&guider_ui);
    custom_init(&guider_ui);

    for (;;)
    {
        vTaskDelay(lv_timer_handler());
    }
}

/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief Main function
 */
int main(void)
{
    BaseType_t stat;

    /* Init board hardware. */
    BOARD_InitHardware();
    DEMO_InitUsTimer();

    /* Use 16 MHz clock for the FLEXCOMM2 */
	CLOCK_AttachClk(kSFRO_to_FLEXCOMM2);

	/* LCDIC clock. */
	CLOCK_AttachClk(kMAIN_CLK_to_LCD_CLK);
	/* 260 MHz divided by 9 = ~28.8 MHz*/
	CLOCK_SetClkDiv(kCLOCK_DivLcdClk, 9);
	RESET_PeripheralReset(kLCDIC_RST_SHIFT_RSTn); //kDMIC_RST_SHIFT_RSTn


	/* DMIC source from audio pll, divider 12, 12.288M/12=1.024MHZ */
	CLOCK_AttachClk(kAUDIO_PLL_to_DMIC_CLK);
	CLOCK_SetClkDiv(kCLOCK_DivDmicClk, 12);

	/* DMA */
	DMA_Init(DMA0);
	NVIC_SetPriority(DMA0_IRQn, 3);
	/* inputmux */
	INPUTMUX_Init(INPUTMUX);
	RESET_PeripheralReset(kINPUTMUX_RST_SHIFT_RSTn);
	float x = 69.420;

	PRINTF("\r\n");
	PRINTF("****************************************\r\n");
	PRINTF("**      RW612 Smart AirCon Demo       **\r\n");
	PRINTF("****************************************\r\n");
	PRINTF("\r\n");
	PRINTF("X: %0.2f \r\n", x);



	GPH_Process = xEventGroupCreate();

	stat = xTaskCreate(Lvgl_Task, "Lvgl_Task", configMINIMAL_STACK_SIZE + 800, NULL, configMAX_PRIORITIES - 6, NULL);

	if (pdPASS != stat)
	{
		PRINTF("Failed to create lvgl task");
		while (1)
			;
	}

	if (xTaskCreate(VIT_Task, "VIT_Task", 200 + 1024, NULL, configMAX_PRIORITIES - 4, NULL) !=
			pdPASS)
	{
		PRINTF("\r\nFailed to create VIT task\r\n");
		while (1)
			;
	}

	if (xTaskCreate(Graphics_Process, "Graphics_Process", configMINIMAL_STACK_SIZE + 600, NULL, configMAX_PRIORITIES - 5, NULL) !=
			pdPASS)
	{
		PRINTF("\r\nFailed to create application task\r\n");
		while (1)
			;
	}

    vTaskStartScheduler();

    for (;;)
    {
    } /* should never get here */
}

/*!
 * @brief Malloc failed hook.
 */
void vApplicationMallocFailedHook(void)
{
    PRINTF("Malloc failed. Increase the heap size.");

    for (;;)
        ;
}

/*!
 * @brief FreeRTOS tick hook.
 */
void vApplicationTickHook(void)
{
    if (s_lvgl_initialized)
    {
        lv_tick_inc(1);
    }
}

/*!
 * @brief Stack overflow hook.
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)pcTaskName;
    (void)xTask;

    for (;;)
        ;
}
