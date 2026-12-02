/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 @file           : main.c
 @brief          : Main program body
 ******************************************************************************
 * \mainpage
 *  # 各種關於STM32F407的測試
 *  目前的進度：
 *  	- 板上LED的操作
 *  	- printf和scanf的重寫
 *  	- TCA555,I2C擴充IO的寫入;但讀取有待測試
 *  	- TM1638的寫入;讀取有待測試
 *  	- 完成EEPROM AT24C32以及AT24C02的讀寫
 *  	- 完成OLED 螢幕開啟以及關閉的功能
 *
 * # EEPROM的檔案結構
 * ├── Core<br/>
 * │   ├── Inc<br/>
 * │   │   ├── eeprom_handler.h    // EEPROM操作接口<br/>
 * │   │   ├── data_recovery.h     // 数据恢复机制<br/>
 * │   │   └── error_handler.h     // 错误处理系统<br/>
 * │   ├── Src<br/>
 * │   │   ├── eeprom_handler.c    // EEPROM底层驱动<br/>
 * │   │   ├── data_recovery.c     // 数据恢复实现<br/>
 * │   │   ├── error_handler.c     // 错误处理实现<br/>
 * │   │   └── main.c             // 主程序<br/>
 *
 * #IO setup:<br/>
 * I2C1 GPIO Configuration<br/>
 *  PB6     ------> I2C1_SCL<br/>
 *	PB7     ------> I2C1_SDA<br/>
 *
 * USART2 GPIO Configuration<br/>
 *	PA2     ------> USART2_TX<br/>
 * 	PA3     ------> USART2_RX<br/>
 * USART3 GPIO Configuration<br/>
 *
 * TM1638 GPIO Configuration<br/>
 *	PC4     ------> SEG_CLK<br/>
 * 	PC5     ------> SEG_DIO<br/>
 * 	PB0     ------> SEG_STB<br/>
 *
 *　SPI GPIO Configuration<br/>
 *  VCC
 *  PE10 	------> SPI1_CS_Pin<br/>
 *  PA7		------> SPI1_MOSI_Pin<br/>
 *  PA5		------> SPI1_SCK_Pin<br/>
 *  PA6		------> SPI1_MISO_Pin<br/>
 *  
 * SPI Panel ili9225
 *  VCC
 *  GND
 *  GND
 *  NC
 *  NC
 *  NC
 *  PA5		------> SPI1_SCK_Pin<br/>
 *  PA6		------> SPI1_MISO_Pin<br/>
 *  PE7		------> 9552_RS_Pin<br/>
 *  PE8		------> 9552_RTS_Pin<br/>
 *  PE9		------> 9552_CS_Pin<br/>
 
 * I2C Address:
 * AT24C02				0x57 / 0x50  ok
 * SH1106				0x3C         ok
 * RTC(DS3231/ DS1307) 	0x68         ok
 * ADS1115(ADC)			0x48         ok
 * mcp4725              0x61		 ok
 * TCA9685              0x40		 ok
 * PCA9548_I2C Mux 		0x70		 ok
 * PCF8574 I2C_LCM      0x27
 *
 * ##版權：<br/>
 * GNU GENERAL PUBLIC LICENSE<br/>
 * Version 3, 29 June 2007<br/>
 * Copyright (C) [2025] [Ethan]<br/>
 * 本程式是一個自由軟體：您可以依照 **GNU 通用公共授權條款（GPL）** 發佈和/或修改，<br/>
 * GPL 版本 3 或（依您選擇）任何更新版本。<br/>
 * 本程式的發佈目的是希望它對您有幫助，但 **不提供任何擔保**，甚至不包含適銷性或特定用途適用性的默示擔保。<br/>
 * 請參閱 **GNU 通用公共授權條款** 以獲取更多詳細資訊。<br/>
 * 您應當已經收到一份 **GNU 通用公共授權條款** 副本。<br/>
 * 如果沒有，請參閱 <https://www.gnu.org/licenses/gpl-3.0.html>。<br/>
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/

#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/**
 * @defgroup Function_selete Function_selete
 * @brief 切換要執行的驅動程式,達到程式執行時的單純性
 * @{
 */

//#define uartPrintfloop
//#define EEPROM
//#define PrintfScanfTestCode
//#define RTCSet
//#define  RTC_Write_interr

//#define RTC_Write


//#define clear_EEPROM
//#define EEPROM_write
//#define EEPROM_read

#define Servo_Moving_by_Ticks

#define TCA555_IO_extern



bool CheckTimeStruct (const RTC_Time* time_to_check );


char line_buffer_main[LINE_BUFFER_SIZE_MAIN];
volatile uint16_t line_buffer_index_main = 0;

uint8_t rx_data;


#ifdef EEPROM
#include "error_handler.h"
#include <I2C_Peripherals.h>

/**
#define EEPROM_I2C_ADDR        0x50  // 7位地址 (A2A1A0接地)

#define EEPROM_PAGE_SIZE       32     // 每頁32字節
#define EEPROM_MAX_ADDR        0x0FFF // 最大地址 (4KB)
#define DATA_WITH_CRC_SIZE(data_size) (data_size + 2)  // 16-bit CRC
*/
#endif



/**  @brief 設定只執行TCA555的程式 */
#ifdef TCA555
#include <I2C_TCA555.h>
#endif
/**
 * @}
 */



/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
//使用者自訂型別定義（Private Typedef）


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
//使用者自訂 #define（Private Define）


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
//	使用者自訂巨集（Private Macro）


/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
//使用者自訂變數（Private Variables）


// 來自 uart_io.c 的外部變數 (根據您的專案定義)
extern volatile uint16_t RxCounter;
extern volatile uint8_t RxFinishFlag;

/* USER CODE END PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PFP */
//使用者自訂「函式原型（Private Function Prototypes）



/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//用來放「使用者自訂函式（Private User Code）」的實作


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  /**
     * @defgroup Initialize Initialize
     * @brief Initialize all configured peripherals
     * @{
     */

    /**
     * @brief  GPIO初始化
     * param  無
     * @return 無
     * @note   這裡可以寫一些額外的備註
     * @warning 這裡可以寫警告資訊
     */
  MX_GPIO_Init();

  /**
     * @brief  SPI1初始化
	 * @note   SPI1 GPIO Configuration
	 * @note   PA5     ------> SPI1_SCK
	 * @note   PA6     ------> SPI1_MISO
	 * @note   PA7     ------> SPI1_MOSI
	 * @note   PE10    ------> SPI1_CS
     * param  無
     * @return 無

     */
  MX_SPI1_Init();

  /**
  * @brief  SPI2初始化
  * @note   SPI2 GPIO Configuration
  * @note   PB13     ------> SPI2_SCK
  * @note   PB14     ------> SPI2_MISO
  * @note   PB15     ------> SPI2_MOSI
  * @note   PB12     ------> SPI2_CS
  * 
  * param  無
  * @return 無

     */
   MX_SPI2_Init();

  
  /**
      * @brief  USART2初始化
      * param  無
      * @return 無
      */

  MX_USART2_UART_Init();

  /**
      * @brief  USART3初始化
      * param  無
      * @return 無
      * 說明：備用,所以不會初始化
      */
  
  MX_USART3_UART_Init();


  
  /**
     * @brief  I2C 1 初始化
     * I2C1 GPIO Configuration
 	 * PB6     ------> I2C1_SCL
 	 * PB7     ------> I2C1_SDA
     * param  無
     * @return 無
     */
  MX_I2C1_Init();


  /**
     * @brief  I2C 2 初始化
     * I2C2 GPIO Configuration
     * PB10     ------> I2C2_SCL
     * PB11     ------> I2C2_SDA
     * param  無
     * @return 無
     */

  //MX_I2C2_Init();
  
    /**
      * @brief  Tim初始化
      * PWM GPIO Configuration
      * param  無
      * @return 無
      * 備用,先不使用
 	  *
    */  
    MX_TIM1_Init();

  

  /* USER CODE BEGIN 2 */
  uart_io_init(); // 初始化UART輸入輸出
  /**
    * @}
    */  //確保 `Initialize` 進入 `Initialize` 群組



    /**
       * @brief  usb 初始化
	   * @note   USB OTG FS GPIO Configuration
	   * PA12     ------> OTG_FS_DP
	   * PB11     ------> OTG_FS_DM
       * param  無
       * @return 無
       */
  
  //MX_USB_OTG_FS_PCD_Init();
  

  /**
      * @brief  CRC 初始化
      * @note   
      * param  無
      * @return 無
      */

  //MX_CRC_Init();

  /**
      * @brief  SDIO 初始化
      * @note
      * param  無
      * @return 無
      */
printf("\n wait SDIO......\n");
  MX_SDIO_SD_Init();

  /* USER CODE BEGIN 2 */

  //掃描所有I2C的設備

  printf("\n\n ***************init TCA9548*************** \n\n");
  /*  I2C MUX TCA9548 初始化 */
  #ifdef use_TCA9548

  if (TCA9548_Init() != TCA9548_OK) {
      printf("TCA9548 init failed!\n");
      HAL_Delay(1000);
      while(1){};		//直接結束

      //return 1;
  }

  printf("\n\n ***************TCA9548 init ok *************** \n\n");

#endif   /*  I2C MUX TCA9548 初始化 */

  /* 掃描所有的 i2C 的週邊 以及相對應位址 */
  // 執行掃描

  /* 輪著週邊初始化 */

  if (APP_I2C_Init() != I2C_OK) {
      printf("No device \n \t END");
        HAL_Delay(100);
        while(1){};		//直接結束
        return 1;             // main 回傳 int，不要直接回傳 I2C_Status
    }
  // --- 初始化結束，裝置已待命 ---



//#define PWM_Servo_motor

#ifdef oled
	//SH1106 1.3 inch OLED address= 0x3C
	#ifdef use_TCA9548
		if (TCA9548_SelectByAddress(0x3C) != HAL_OK) {
			printf(" Oled 沒準備好,或是不存在 \n\n");
		}
	#endif

	  SH1106_Fill(SH1106_COLOR_BLACK);
	  SH1106_UpdateScreen();
	  //SH1106_ShowRawBuffer(UI); // ✅ 一行顯示匯出的圖片
      APP_OLED_ParticleTransition();

	  HAL_Delay(500);


		// 設定游標位置（例如 X=0, Y=0）
	  SH1106_Fill(SH1106_COLOR_BLACK);
	  SH1106_GotoXY(0, 20);
	  /*
	   *  Font_11x18每行可以印出11個字
	   * Font_7x10每行可以印出18個字
	   * 如果斷行符號超過螢幕,很可能會無法斷行
	   *
	   * */
		SH1106_Puts_line_break("System init ok\n", &Font_7x10, SH1106_COLOR_WHITE);

		SH1106_UpdateScreen();
#endif


/*
 * 舵機控制程式
 * 輸入：角度
 *
 * */

#ifdef PWM_Servo_motor
		printf("\n Moving Servo to 90 deg...\n");
	#ifdef use_TCA9548
	      if (TCA9548_SelectByAddress(PCA9685_ADDR) != HAL_OK) {
	    	  printf("PCA9685 Fail \n");
	    	  while(1){}
	      }else{
	    	  printf("PCA9685 ok \n");
	      }
	      #endif

	#ifdef Servo_Moving_by_Ticks

	      for(int i=5; i<= 10;i++){
	    	  PCA9685_SetPWM(1 , i);// 通道 0，0度
	    	  printf("\n\n %d tick",i);
	          HAL_Delay(5);	 //停一秒,用示波器看波形變化
	          //HAL_Delay(1000); //停 10ms，整個過程約 4 秒，舵機會非常平順地轉過去
	      }

	#elif Servo_Moving_by_angle  //Servo_Moving_by_angle
			for (int angle = 0; angle <= 180; angle++) {
	         // 將角度換算成 Ticks
	         int ticks = 102 + (angle * 410 / 180);
	         PCA9685_SetPWM(1, ticks);
	         HAL_Delay(10);
	      }

	#endif

#endif


  //時間設定

#ifdef time_setting
	//  * RTC(DS3231/ DS1307) I2C address = 0x68

	#ifdef use_TCA9548
	  if (TCA9548_SelectByAddress(0x68) != HAL_OK) {
		  printf("\n設備不存在\n");
	  }
	#endif
		  APP_RTC_SetupInteractive();
		  APP_RTC_ShowTimeAndTemp();
		  APP_UART_Poll();

#endif


//ADC設定

#ifdef DAC_MCP4725

		//模板開始
		#ifdef use_TCA9548
		    //要執行下面這行,必須先執行  Scan_I2C_Address();
		    //但這是系統一開始就該做的,所以不太需要特別說明;
		    //不過,狗工程師很多,寫個說明,以防萬一
		  if (TCA9548_SelectByAddress(0x61) != HAL_OK) {
			  printf("\n設備不存在這個頻道\n");
		  }

		#endif
		  //程式主體
		  //設定電壓,同時判斷裝置還活著沒
		  if(MCP4725_SetVoltage(2.2,4.9) != HAL_OK){
			  printf("\n設備不存在\n");
		  }
		  printf("\nMCP4725 ok\n");

#endif

#ifdef ADC_1115
	//ADS1115 I2C address = 0x48
	    float adc_voltage = 0.0f;

	#ifdef use_TCA9548
	  if (TCA9548_SelectByAddress(0x48) != HAL_OK) {
		  printf("ADC Fail \n\n");
		  while(1){}
	  }else{
		  printf("ADC ok \n\n");
	  }

	#endif

    APP_ADS1115_Config(ADS1115_MUX_AIN0, ADS1115_PGA_ONE,
                       ADS1115_DATA_RATE_128, 1);
    HAL_Delay(50);              // 等它轉換穩定

    // 呼叫你的封裝函式讀取
    if (APP_ADS1115_Read(&adc_voltage) == HAL_OK) {
    	// 注意：ADS1115 讀出來的單位是「毫伏 (mV)」
    	printf("ADC 電壓: %.3f V\r\n", adc_voltage / 1000.0f);
    } else {
    	printf("ADC 讀取失敗!\n");
    }

#endif


#ifdef TCA555_IO_extern

	  // 初始先全滅
    if (TCA9555_WriteOutput(0xFF,0xFF) != HAL_OK) {
        	printf("TCA9555 寫入失敗！\n");
        }

    TCA9555_SetPinDirection(0,1);//pin0, output
    TCA9555_WritePin(0,0);//pin0, out, 1
    TCA9555_SetPinDirection(1,1);//Pin1,input
    HAL_Delay(10);

#endif


//#define on_off_screen
//#define Horse_run

#define LCM
#ifdef LCM

/*
    LCM_Backlight(0);
    HAL_Delay(1000);
    LCM_Backlight(1);
    HAL_Delay(1000);*/

    printf("LCM test \n");

    if (LCM_Print("Hellow LCM ") != HAL_OK){
    	printf("LCM Fail");
    }
    HAL_Delay(10);      // Clear 指令需要較長時間

    if (LCM_Print("Hellow ") != HAL_OK){
    	printf("LCM Fail");
    }
    HAL_Delay(30);      // Clear 指令需要較長時間


#endif

#define clock
    //clock test begin
#ifdef clock
    	  LCM_Clear(); 		  //清除螢幕

		  while (1)
		  {
			  uint32_t last_clock_update = 0;

			  /* UART 輪詢（非阻塞） */
			  APP_UART_Poll();

			  /* 每 500ms 更新一次 OLED 時鐘 */
			  if (HAL_GetTick() - last_clock_update >= 500) {
				  last_clock_update = HAL_GetTick();
				  APP_OLED_UpdateClock();   /* 讀 RTC + 溫度 → 刷 OLED */
				  APP_LCM_UpdateClock();
			  }
			  /* 若要同時在 UART 上輸出時間，可在這裡偶爾呼叫 APP_RTC_ShowTimeAndTemp() */
		  }
#endif
//clock test end

while(1){

		  }

}
//main end



    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

  /* USER CODE END 3 */



/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */



/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */



