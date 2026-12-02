/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
  * �p�G�n�s�W�բޢש΢բޢ�,�i�H�����ק�o���ɮ�
  * ���]�n�]�wPE7 ���բޢע�,���w�q�U����ӰѼ�
  * #define GPI_PE7_Pin GPIO_PIN_7 
  * #define GPI_PE7_GPIO_Port GPIOE
  * �w�qGPI_PE7_Pin�M GPI_PE7_GPIO_Port �����ܼƬ� GPIO_PIN_7 �M GPIOE
  * �ܩ�ӫ��]�w�N�n��gpio.c����h�]�w
  * 
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>//ok
#include <string.h>//ok
#include <stdlib.h>//ok
#include <stdint.h>

#include "uart_io.h"//ok
//#include <I2C_OLED_SSD1306>
#include "Tools.h"
#include "error_handler.h"
#include "ring_buffer.h"
#include "tim.h"
#include "i2c.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"
#include "sdio.h"
#include "usb_otg.h"
#include "crc.h"
#include <ctype.h>
#include <I2C_Device/I2C_Peripherals.h>
#include <I2C_Device\I2C_APP.h>
#include "I2C_Device\ads1115.h"
#include "I2C_Device\I2C_MCP4725.h"//ok
#include "I2C_Device\I2C_TCA9548.h"        // TCA9548 的 API
#include <OLED/I2C_OLED_SH1106.h>
#include <OLED/I2C_OLED_horse_anim.h>


/*
#include <I2C_Device\I2C_APP.h>
#include "I2C_Device\ads1115.h"
#include "I2C_Device\I2C_MCP4725.h"//ok
#include "I2C_Device\I2C_TCA9548.h"        // TCA9548 的 API
*/
                                  
//#include "EXT_ADC/ads1115.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */


#define MAX_INPUT_LEN 32 // 输入字符串最大长度
#define MAX_INPUT_LEN_MINIMAL 32
#define MAX_COMMAND_LEN_MAIN 32                         // UART 命令行的最大允許字符數 (不包括 '\0')
#define LINE_BUFFER_SIZE_MAIN (MAX_COMMAND_LEN_MAIN + 1) // <<<< 在此處定義！ 行緩衝區大小（+1 用於 '\0'）

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */


/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define PC14_OSC32_IN_Pin GPIO_PIN_14
#define PC14_OSC32_IN_GPIO_Port GPIOC
#define PC15_OSC32_OUT_Pin GPIO_PIN_15
#define PC15_OSC32_OUT_GPIO_Port GPIOC
#define PH0_OSC_IN_Pin GPIO_PIN_0
#define PH0_OSC_IN_GPIO_Port GPIOH
#define PH1_OSC_OUT_Pin GPIO_PIN_1
#define PH1_OSC_OUT_GPIO_Port GPIOH
#define OTG_FS_PowerSwitchOn_Pin GPIO_PIN_0
#define OTG_FS_PowerSwitchOn_GPIO_Port GPIOC
#define B1_Pin GPIO_PIN_0
#define B1_GPIO_Port GPIOA
#define SPI1_SCK_Pin GPIO_PIN_5
#define SPI1_SCK_GPIO_Port GPIOA
#define SPI1_MISO_Pin GPIO_PIN_6
#define SPI1_MISO_GPIO_Port GPIOA
#define SPI1_MOSI_Pin GPIO_PIN_7
#define SPI1_MOSI_GPIO_Port GPIOA
#define SEG_CLK_Pin GPIO_PIN_4
#define SEG_CLK_GPIO_Port GPIOC
#define SEG_DIO_Pin GPIO_PIN_5
#define SEG_DIO_GPIO_Port GPIOC
#define SEG_STB_Pin GPIO_PIN_0
#define SEG_STB_GPIO_Port GPIOB
#define BOOT1_Pin GPIO_PIN_2
#define BOOT1_GPIO_Port GPIOB
#define ILI9552_RS_Pin GPIO_PIN_7
#define ILI9552_RS_GPIO_Port GPIOE
#define ILI9552_RTS_Pin GPIO_PIN_8
#define ILI9552_RTS_GPIO_Port GPIOE
#define ILI9552_CS_Pin GPIO_PIN_9
#define ILI9552_CS_GPIO_Port GPIOE
#define SPI1_CS_Pin GPIO_PIN_10
#define SPI1_CS_GPIO_Port GPIOE
#define SPI2_CS_Pin GPIO_PIN_11
#define SPI2_CS_GPIO_Port GPIOE
#define LD4_Pin GPIO_PIN_12
#define LD4_GPIO_Port GPIOD
#define LD3_Pin GPIO_PIN_13
#define LD3_GPIO_Port GPIOD
#define LD5_Pin GPIO_PIN_14
#define LD5_GPIO_Port GPIOD
#define LD6_Pin GPIO_PIN_15
#define LD6_GPIO_Port GPIOD
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
