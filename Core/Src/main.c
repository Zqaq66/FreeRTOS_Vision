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
#include "stdint.h"
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "Encoder.h"
#include "Motor.h"
#include "VI_Uart.h"
#include "PStwo.h"
#include "pid.h"
#include "usbd_cdc_if.h"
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
//定时相关变量
uint32_t g_timer_1ms = 0;
uint32_t g_timer_5ms = 0;
uint32_t g_timer_10ms = 0;
uint32_t g_timer_20ms = 0;

char USART3_ReceiveString[50];		//接收发送过来的字符
uint8_t APP_RxFlag = 0;;			//定义app接收数据包标志位

char VI_ReceiveString[50];		//接收发送过来的字符
uint8_t RxFlag = 0;					//定义了OpenMV接收数据包标志位

extern int PS2_LX,PS2_LY,PS2_RX,PS2_RY,PS2_KEY; 	//PS2相关变量
int mode = 2;										//0自动 1app 2手柄

int c_state = 0;

short encoder[4][2]={0};	//4个编码器的值,过去值

//float Velocity_KP=2,Velocity_KI=0.3,Velocity_KD=0;		//速度控制PID参数

//

char string[50]="";
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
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
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = GPIO_PIN_12;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_RESET);
	HAL_Delay(100);
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_USART1_UART_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */
	PS2_Init();					//手柄初始化
	PS2_SetInit();
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
	__HAL_TIM_MOE_ENABLE(&htim1);
	__HAL_TIM_CLEAR_FLAG(&htim1,TIM_FLAG_BREAK);

	//电机初始化,psc=105,arr=100,f=16kHz,范围0-100
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
// 		//以下函数每5ms执行一次
// 		if(g_timer_5ms==1)	//5ms
// 		{
// 			g_timer_5ms = 0;
//
// 			/*encoder[0][1] =	encoder[0][0];
// 			encoder[1][1] = encoder[1][0];
// 			encoder[2][1] =	encoder[2][0];
// 			encoder[3][1] = encoder[3][0];
//
// 			encoder[0][0] =	Read_Encoder(2);
// 			encoder[1][0] = Read_Encoder(3);
// 			encoder[2][0] =	Read_Encoder(4);
// 			encoder[3][0] = Read_Encoder(5);*/
//
// 			/*Ctrl_A.Encoder = (encoder[0][0]-encoder[0][1])*100/1364;
// 			Ctrl_B.Encoder = (encoder[1][0]-encoder[1][1])*100/1364;
// 			Ctrl_C.Encoder = (encoder[2][0]-encoder[2][1])*100/1364;
// 			Ctrl_D.Encoder = (encoder[3][0]-encoder[3][1])*100/1364;*/
//
//
// 			if (c_state)
// 			{
// 				Soft_Control(&Ctrl_A);
// 				Soft_Control(&Ctrl_B);
// 				Soft_Control(&Ctrl_C);
// 				Soft_Control(&Ctrl_D);
// 				Set_Pwm(Ctrl_A.Output,Ctrl_B.Output,Ctrl_C.Output,Ctrl_D.Output);
// 				//CDC_Transmit_FS("1\r\n",strlen("1\r\n"));
// 			}
//
// 			else Set_Pwm(0,0,0,0);
//
// 			//sprintf(string,"%d,%d,%d\r\n",(int)((encoder[3][0]-encoder[3][1])*9.27/44),(int)(Velocity_KP*10),pwm_targetD);
// 			sprintf(string,"%d,%d,%d\r\n",c_state,PS2_KEY,Ctrl_A.Output);
// 			CDC_Transmit_FS(string,strlen(string));
// 		}
//
// 		//以下函数每10ms执行一次
// 		if(g_timer_10ms==1)
// 		{
// 			g_timer_10ms = 0;
// 			//读取PS2手柄的摇杆和按键值
// 			PS2_Read();
//
// 			if (PSB_PAD_UP == PS2_KEY)
// 			{
// 				c_state = 1;
// 			}else if (PSB_PAD_DOWN == PS2_KEY)
// 			{
// 				c_state = 0;
// 			}
//
// 			if(PS2_KEY==9)				//按下9键，切换为APP模式
// 				mode = 1;
// 			else if(PS2_KEY==10)		//按下10键，切换为手柄模式
// 				mode = 2;
// 			else if(PS2_KEY==11)		//按下11键，切换为自动模式
// 				mode = 0;
// 		}
//
// 		//以下函数每20ms执行一次
// 		if(g_timer_20ms==1)
// 		{
// 			g_timer_20ms = 0;
// 			//APP模式
// 			if(mode==1)
// 			{
// 				//接收到手机发的信息
// 				if(APP_RxFlag == 1)
// 				{
// 					//处理完成后，清零接收数据包标志位清零，否则将无法接收后续数据包
// 					APP_RxFlag = 0;
// 					//接收到后退信号，小车向后退
// 					if(strcmp(USART3_ReceiveString,"adva") == 0)
// 					{
// 						Advanced();
// 					}
// 					//接收到前进信号，小车前进
// 					else if(strcmp(USART3_ReceiveString,"back") == 0)
// 					{
// 						Back();
// 					}
// 					//接收到停止信号，小车停止
// 					else if(strcmp(USART3_ReceiveString,"stop") == 0)
// 					{
// 						Stop();
// 					}
// 					//接收到左自转信号，小车左自转
// 					else if(strcmp(USART3_ReceiveString,"left") == 0)
// 					{
// 						Left();
// 					}
// 					//接收到右自转信号，小车右自转
// 					else if(strcmp(USART3_ReceiveString,"righ") == 0)
// 					{
// 						Right();
// 					}
// 				}
// 			}
// 			//OpenMV模式
// 			if(mode==0)
// 			{
// 				//收到OpenMV发来的消息
// 				if(RxFlag==1)
// 				{
// 					//处理完成后，清零接收数据包标志位清零，否则将无法接收后续数据包
// 					RxFlag = 0;
// 					//接收到羽毛球在右边的信号，小车向右自转
// 					if(strcmp(VI_ReceiveString,"right") == 0)
// 					{
// 						Right();
// 					}
// 					//接收到羽毛球在左边的信号，小车向左自转
// 					else if(strcmp(VI_ReceiveString,"left") == 0)
// 					{
// 						Left();
// 					}
// 					//接收到羽毛球在前方的信号，小车前进
// 					else if(strcmp(VI_ReceiveString,"vertical") == 0)
// 					{
//
// 						Advanced();
// 					}
// 					else if(strcmp(VI_ReceiveString,"none") == 0)
// 					{
// 						Stop();
// 					}
// 				}
// 			}
// 			//手柄模式
// 			/*if(mode==2)
// 			{
// 				//左摇杆X方向模拟量小于20，小车左自转
// 				if(PS2_LX<=20)
// 				{
// 					Left();
// 				}
// 				//左摇杆X方向模拟量大于240，小车右自转
// 				else if(PS2_LX>=240)
// 				{
// 					Right();
// 				}
// 				//左摇杆Y方向模拟量小于20，小车前进
// 				else if(PS2_LY<=20)
// 				{
// 					Advanced();
// 				}
// 				//左摇杆Y方向模拟量大于240，小车后退
// 				else if(PS2_LY>=240)
// 				{
// 					Back();
// 				}
// 				else if(PS2_RX<=20)
// 				{
// 					Left_Round();
// 				}
// 				else if(PS2_RX>=240)
// 				{
// 					Right_Round();
// 				}
// 				//不满足上述情况，小车停止
// 				else
// 				{
// 					Stop();
// 				}
// 			}*/
// 			if (mode == 2)
// 			{
// 				Move_Mecanum.vx = (int8_t)(-(PS2_LY-128)*100/128);
// 				Move_Mecanum.vy = (int8_t)(-(PS2_LX-128)*100/128);
// 				Move_Mecanum.wz = (int8_t)((PS2_RX-128)*100/128);
// 				Macnamum_Calculate(&Move_Mecanum);
// 				Ctrl_A.Target = Move_Mecanum.wheel_Output[0];
// 				Ctrl_B.Target = Move_Mecanum.wheel_Output[1];
// 				Ctrl_C.Target = Move_Mecanum.wheel_Output[2];
// 				Ctrl_D.Target = Move_Mecanum.wheel_Output[3];
// 				/*PID_A.Target = 100;
// 				PID_B.Target = 100;
// 				PID_C.Target = 100;
// 				PID_D.Target = 100;*/
// 			}
// 			/*if(mode==2)
// 			{
// 				//左摇杆X方向模拟量小于20，小车左自转
// 				if(PS2_LX<=20)
// 				{
// 					pwm_targetA=100;
// 					pwm_targetB=-100;
// 					pwm_targetC=-100;
// 					pwm_targetD=100;
// 				}
// 				//左摇杆X方向模拟量大于240，小车右自转
// 				else if(PS2_LX>=240)
// 				{
// 					pwm_targetA=-100;
// 					pwm_targetB=100;
// 					pwm_targetC=100;
// 					pwm_targetD=-100;
// 				}
// 				//左摇杆Y方向模拟量小于20，小车前进
// 				else if(PS2_LY<=20)
// 				{
// 					pwm_targetA=100;
// 					pwm_targetB=100;
// 					pwm_targetC=100;
// 					pwm_targetD=100;
// 				}
// 				//左摇杆Y方向模拟量大于240，小车后退
// 				else if(PS2_LY>=240)
// 				{
// 					pwm_targetA=-100;
// 					pwm_targetB=-100;
// 					pwm_targetC=-100;
// 					pwm_targetD=-100;
// 				}
// 				else if(PS2_RX<=20)
// 				{
// 					pwm_targetA=-50;
// 					pwm_targetB=50;
// 					pwm_targetC=-50;
// 					pwm_targetD=50;
// 				}
// 				else if(PS2_RX>=240)
// 				{
// 					pwm_targetA=50;
// 					pwm_targetB=-50;
// 					pwm_targetC=50;
// 					pwm_targetD=-50;
// 				}
// 				//不满足上述情况，小车停止
// 				else
// 				{
// 					pwm_targetA=0;
// 					pwm_targetB=0;
// 					pwm_targetC=0;
// 					pwm_targetD=0;
// 				}
// 			}*/
// 		}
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
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV8;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
