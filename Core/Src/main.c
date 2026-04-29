/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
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
#include "main.h"
#include "usart.h"
#include "gpio.h"
#include "LoraSend.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "itm.h"
#include "printITM.h"
#include <stdint.h>
#include <string.h>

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
char rx_byte;
char rx_buffer[64];
uint8_t rx_index = 0;
//uint16_t rx_size = 0;
volatile uint8_t command_finished = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */

  ITM_Init();
  HAL_Delay(1000);
  /* 1. Hardware Reset */
HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_RESET);
HAL_Delay(200); 

/* 2. Start "listening" while it's still OFF */
//__HAL_UART_CLEAR_OREFLAG(&huart2);
// Start listening before sending
HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)rx_buffer, 64);
//HAL_UART_Receive_IT(&huart2, (uint8_t *)&rx_byte, 1);
command_finished = 0;
HAL_Delay(2000);

/* 3. Release Reset */
HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_SET);

/* 4. Wait specifically for the Boot String to finish */
uint32_t bootStart = HAL_GetTick();
while(!command_finished && (HAL_GetTick() - bootStart < 2000)); 

if(command_finished) {
    printITMport(0, "Module Booted: %s\n", rx_buffer);
    command_finished = 0;
    memset(rx_buffer, 0, sizeof(rx_buffer));
}
 char *cmd = "mac reset 868\r\n"; 
//LoRa_SendCommand("mac reset 868\r\n", rx_buffer, sizeof(rx_buffer), &command_finished);
LoRa_SendCommand(cmd, rx_buffer, 
  sizeof(rx_buffer), &command_finished);
//HAL_Delay(500);

/*  --- Porting your Teensy Code --- */
/*LoRa_SendCommand("mac reset 868\r\n");
HAL_Delay(500);

LoRa_SendCommand("mac set appeui 1122334455667788\r\n");
LoRa_SendCommand("mac set deveui 0004A30B001B93FD\r\n");
LoRa_SendCommand("mac set appkey 11111111111111111111111111111111\r\n");

printITMport(0, "Joining LoRaWAN Network...\n");
LoRa_SendCommand("mac join otaa\r\n"); */


// Send Reset exactly like Teensy
  
  //HAL_UART_Transmit(&huart2, (uint8_t *)cmd, strlen(cmd), 1000);

  // printfUARTport(&huart2, cmd);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1) {
    // int counter = 0;
    if (command_finished) {
      char command[64];
      strcpy(command, cmd);
      command[strlen(command)-2] = '\0'; // Remove \r\n for cleaner output
      printITMport(0, "RN2483 response to \"%s\" is: %s\n", command, rx_buffer);

      // Clear buffer for next command
      memset(rx_buffer, 0, sizeof(rx_buffer));
      rx_index = 0;
      command_finished = 0;
    }
    HAL_GPIO_WritePin(GPIOB, LD1_Pin | LD3_Pin | LD2_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(GPIOB, LD1_Pin | LD3_Pin | LD2_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);

    /* In your while(1) loop */

    //
    // printfUARTport(&huart3, "Hello World! UART print: %d\r\n", counter);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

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
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
/* void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  if (huart->Instance == USART2) {
    if (rx_byte != '\n' && rx_index < 63) {
      rx_buffer[rx_index++] = rx_byte;
    } else {
      rx_buffer[rx_index] = '\0';
      command_finished = 1;
      rx_index = 0;
    }
    // CRITICAL: Restart the interrupt for the next byte
    HAL_UART_Receive_IT(&huart2, (uint8_t *)&rx_byte, 1);
  }
} */

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART2)
    {
        rx_buffer[Size] = '\0'; // Null-terminate the string
        //rx_size = Size;
        command_finished = 1;       // Notify main loop
        
        // Restart the idle interrupt for the next response
        HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t*)rx_buffer, 64);
    }
}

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
  while (1) {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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
  /* User can add his own implementation to report the file name and line
     number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file,
     line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
