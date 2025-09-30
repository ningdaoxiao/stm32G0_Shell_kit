/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2022 STMicroelectronics.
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
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
// #include "oled.h"
#include "oled_u8g2.h"
#include "u8g2.h"
#include <stdio.h>
#include <string.h>
#include "shell_port.h"
#include "shell.h"

#include "drv_tps55289.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define version "Version:V1.0.003"
#define IR219_adr 0x48
#define ThreeAxis_adr 0x15
#define E2PROM_adr 0x50 // 0101 A2 A1 A0 W/R  A2A1A0=000
#define IP2368_adr 0x75
#define RTC_adr 0x51
#define CMD_BUFFER_SIZE 100
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t Buffer[1];
char cmd_buffer[CMD_BUFFER_SIZE];
uint8_t recv_buf = 0;
// U8g2 OLED 句柄

// RTC 时间结构体
typedef struct
{
  uint16_t year;  // 年
  uint8_t month;  // 月
  uint8_t day;    // 日
  uint8_t hour;   // 时
  uint8_t minute; // 分
  uint8_t second; // 秒
} rtc_time;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */
void LCD_test(uint8_t hightime, uint8_t lowtime);

void I2C_ADR_SCAN(uint8_t i2c_chx);
void I2C_reg_read_printf(I2C_HandleTypeDef *hi2c, uint8_t i2c_adr, uint8_t reg_adr);
uint8_t I2C_reg_read(I2C_HandleTypeDef *hi2c, uint8_t i2c_adr, uint8_t reg_adr);
void I2C_Write(I2C_HandleTypeDef *hi2c, uint16_t i2c_adr, uint16_t reg_adr, uint8_t reg_data);

void IR219_reg_read(void);
void IR219_set(void);

void ThreeAxis_reg_read(void);

void process_command(char *cmd);
void print_cmd_help(void);

void IP2368_reg_read(void);
void read_BAT_SOC(void);

void RTC_reg_read(void);
void RTC_GetDateTime(rtc_time *time);
void RTC_SetDateTime(uint8_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second);

void HexToString(uint32_t hexValue, char *strBuffer, size_t bufferSize);
uint8_t bcd_to_decimal(uint8_t bcd_value);
uint8_t decimal_to_bcd(uint8_t val);
// void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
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
  int32_t mcu_temperature = 0;
  uint16_t vbus_value;
  uint16_t ADC_Value;
  uint16_t ADC_test_number = 0;
  int integer;
  float floating_point;
  char character;
  char string[100];
  char strBuffer[20];
  char reg_adr = 0x00;
  uint8_t reg_data = 0xF0;
  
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
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_ADC1_Init();
  MX_I2C2_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */

  // OLED_Init();
  //使能串口中断接收
	userShellInit();
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  // OLED_ShowString(0, 0, "bulding...", 12);
//  printf("bulding...  \r\n");
//  HAL_Delay(1000);
//  printf("OS version: %s \r\n", version);


  // OLED_ShowString(0, 1, version, 12);

  //-----------------------
  //	I2C_reg_read_printf(IR219_adr,0x00);
  // i2c ir219 reg read
  // IR219_reg_read();

  // 设置初始日期时间（例如：2024年9月29日 12:30:00）
  //RTC_SetDateTime(24, 9, 29, 12, 30, 0);

  // i2c ir219 reg set

  //	I2C_Write(&hi2c1,IR219_adr,0x04,0x4B);
  //	HAL_Delay(100);
  //	I2C_Write(&hi2c1,IR219_adr,0x05,0x00);
  //	HAL_Delay(100);
  //	I2C_Write(&hi2c1,IR219_adr,0x06,0x7F);
  //	HAL_Delay(100);
  //	I2C_Write(&hi2c1,IR219_adr,0x07,0x11);
  //	HAL_Delay(100)
  //----i2c ir219 reg read
  // printf("Read the IR219 reg values:\r\n");
  // HAL_Delay(1000);
  // IR219_reg_read();
  // printf("Now sleep 10s!\r\n");
  // HAL_Delay(10000);
  // read_BAT_SOC();
  //-------------------------------------
  // OLED_Clear();
  // HAL_Delay(100);
  // OLED_ShowString(0,4,"Tem:   .  C",16);
  // HAL_GPIO_WritePin(GPIOC, MCU_VBUSADC_EN_Pin, GPIO_PIN_SET);
  while (1)
  {
    // uint8_t year, month, day, hour, minute, second;
    // RTC_GetDateTime(&year, &month, &day, &hour, &minute, &second);
    // RTC_reg_read();
//    rtc_time current_time;          // 创建 rtc_time 结构体实例
//    RTC_GetDateTime(&current_time); // 获取日期和时间
//    // 显示年月日
//    // 显示时间
//    // 发送缓冲区到显示器
//    HAL_Delay(1000); // 每秒更新一次
//    printf("Now you can input CMD to control the system!\r\n");
//    scanf("%s", cmd_buffer);
//    printf("Your input is %s \r\n", cmd_buffer);
//    process_command(cmd_buffer);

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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/**
 * @brief 重定向c库函数printf到USARTx
 * @retval None
 */
int fputc(int ch, FILE *f)
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xffff);
  return ch;
}

/**
 * @brief 重定向c库函数getchar,scanf到USARTx
 * @retval None
 */
int fgetc(FILE *f)
{
  uint8_t ch = 0;
  HAL_UART_Receive(&huart1, &ch, 1, 0xffff);
  return ch;
}

void IR219_reg_read(void)
{
  for (uint8_t reg = 0x00; reg <= 0x08; reg++)
  {
    I2C_reg_read_printf(&hi2c1, IR219_adr, reg);
  }
}

void IP2368_reg_read(void)
{
  for (uint8_t reg = 0x00; reg <= 0x81; reg++)
  {
    I2C_reg_read_printf(&hi2c1, IP2368_adr, reg);
  }
}

void RTC_reg_read(void)
{
  // RTC USE
  uint8_t Hours;
  uint8_t Minutes;
  uint8_t Seconds;
  uint8_t Year;
  uint8_t Month;
  uint8_t Day;
  uint8_t week;
  uint8_t x_ref = 16;
  uint8_t y_ref = 1;

  // for (uint8_t reg = 0x00; reg <= 0x0F; reg++)
  // {
  //   I2C_reg_read_printf(&hi2c1, RTC_adr, reg);
  // }
  Year = bcd_to_decimal(I2C_reg_read(&hi2c1, RTC_adr, 0x08));
  Month = bcd_to_decimal(I2C_reg_read(&hi2c1, RTC_adr, 0x07) & 0x0F);
  week = I2C_reg_read(&hi2c1, RTC_adr, 0x06) & 0x07;
  Day = bcd_to_decimal(I2C_reg_read(&hi2c1, RTC_adr, 0x05) & 0x3F);
  Hours = bcd_to_decimal(I2C_reg_read(&hi2c1, RTC_adr, 0x04) & 0x3F);
  Minutes = bcd_to_decimal(I2C_reg_read(&hi2c1, RTC_adr, 0x03) & 0x7F);
  Seconds = bcd_to_decimal(I2C_reg_read(&hi2c1, RTC_adr, 0x02) & 0x7F);
  printf("RTC time: 20%02d/%02d/%02d %02d:%02d:%02d! \r\n", Year, Month, Day, Hours, Minutes, Seconds);
  // OLED_ShowNum()
  // OLED_Clear();
  // OLED_ShowString(0,0,"RTC Time:",10);
  // OLED_ShowString(0,1,"20:",10);
  // OLED_ShowNum(x_ref,y_ref, Year,2,10);
  // OLED_ShowNum(x_ref*2,y_ref, Month,2,10);
  // OLED_ShowNum(x_ref*3,y_ref, Day,2,10);
  // OLED_ShowNum(x_ref*4,y_ref, Hours,2,10);
  // OLED_ShowNum(x_ref*5,y_ref, Minutes,2,10);
  // OLED_ShowNum(x_ref*6,y_ref, Seconds,2,10);
}

// void set_RTC_time(uint8_t Year, uint8_t Month, uint8_t Day, uint8_t Hours, uint8_t Minutes, uint8_t Seconds)
// {

// }

// RTC 读取函数
void RTC_GetDateTime(rtc_time *time)
{
  uint8_t time_data[6];
  HAL_I2C_Mem_Read(&hi2c1, RTC_adr, 0x02, I2C_MEMADD_SIZE_8BIT, time_data, 6, HAL_MAX_DELAY);

  time->year = bcd_to_decimal(time_data[5]) + 2000; // 年份
  time->month = bcd_to_decimal(time_data[4]);       // 月
  time->day = bcd_to_decimal(time_data[3]);         // 日
  time->hour = bcd_to_decimal(time_data[2]);        // 时
  time->minute = bcd_to_decimal(time_data[1]);      // 分
  time->second = bcd_to_decimal(time_data[0]);      // 秒
}

// RTC 设置函数
void RTC_SetDateTime(uint8_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second)
{
  uint8_t time_data[6];
  time_data[0] = decimal_to_bcd(second);
  time_data[1] = decimal_to_bcd(minute);
  time_data[2] = decimal_to_bcd(hour);
  time_data[3] = decimal_to_bcd(day);
  time_data[4] = decimal_to_bcd(month);
  time_data[5] = decimal_to_bcd(year); // 仅保留后两位

  I2C_Write(&hi2c1,RTC_adr,0x08,time_data[5]);
  I2C_Write(&hi2c1,RTC_adr,0x07,time_data[4]);
  I2C_Write(&hi2c1,RTC_adr,0x05,time_data[3]);
  I2C_Write(&hi2c1,RTC_adr,0x04,time_data[2]);
  I2C_Write(&hi2c1,RTC_adr,0x03,time_data[1]);
  I2C_Write(&hi2c1,RTC_adr,0x02,time_data[0]);
}
//-----------------
void read_BAT_SOC(void)
{
  uint8_t bat_soc;
  uint8_t Cap_now;

  uint8_t i = 0;
  uint8_t buf_low;
  uint8_t buf_mid;
  uint8_t buf_high;

  uint16_t bat_voltage;
  uint16_t Vsys_voltage;
  uint16_t bat_out_curret;
  uint16_t bat_in_curret;
  uint16_t bus_out_curret;
  uint16_t bus_in_curret;
  uint16_t Isys_current;
  uint32_t Vsys_pow;
  // 电池剩余电量----------------------
  printf("Read BAT SOC!\r\n-------------------\n");
  bat_soc = I2C_reg_read(&hi2c1, IP2368_adr, 0x30);
  printf("BAT SOC is: %d%%\n", bat_soc); // 以 10 进制格式打印
  // OLED_Clear();
  // OLED_ShowString(0, i, "BAT_SOC:   %", 12);
  // OLED_ShowNum(65, i, bat_soc, 3, 12);
  // i = i + 1;
  // 当前电量----------------------
  Cap_now = I2C_reg_read(&hi2c1, IP2368_adr, 0x06);
  printf("BAT Cap now is: %d%%\n", Cap_now); // 以 10 进制格式打印
  // OLED_Clear();
  // OLED_ShowString(0, i, "Cap_now:   ", 12);
  // OLED_ShowNum(65, i, Cap_now, 3, 12);
  // i = i + 1;
  // 电池电压----------------------
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x50);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x51);
  bat_voltage = (buf_high << 8) | buf_low;
  printf("BAT Voltage is: %dmV\n", bat_voltage); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BAT_V:    mV", 12);
  // OLED_ShowNum(49, i, bat_voltage, 5, 12);
  // i = i + 1;
  // Vsys电压----------------------
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x52);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x53);
  Vsys_voltage = (buf_high << 8) | buf_low;
  printf("Vsys Voltage is: %dmV\n", Vsys_voltage); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BUS_V:    mV", 12);
  // OLED_ShowNum(49, i, Vsys_voltage, 5, 12);
  // i = i + 1;
  // Vsys端输入电流----------------------
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x54);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x55);
  bus_in_curret = (buf_high << 8) | buf_low;
  printf("Vsys input current is: %dmA\n", bus_in_curret); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BUS_C:-    mA", 12);
  // OLED_ShowNum(49, i, bus_in_curret, 5, 12);
  // i = i + 1;
  // Vsys端输出电流----------------------
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x56);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x57);
  bus_out_curret = (buf_high << 8) | buf_low;
  printf("Vsys output current is: %dmA\n", bus_out_curret); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BAT_C:    mA", 12);
  // OLED_ShowNum(49, i, bus_out_curret, 5, 12);
  // i = i + 1;
  // BAT 电芯端电流寄存器0x6E 0x6F----------------------
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x6E);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x6F);
  bat_out_curret = (buf_high << 8) | buf_low;
  printf("BAT PACK input current is: %dmA\n", bat_out_curret); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BUS_C:-    mA", 12);
  // OLED_ShowNum(50, i, bat_out_curret, 5, 12);
  // i = i + 1;
  // 电池端电流寄存器0x70 0x71----------------------
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x70);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x71);
  Isys_current = (buf_high << 8) | buf_low;
  printf("BAT output current is: %dmA\n", Isys_current); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BUS_C:    mA", 12);
  // OLED_ShowNum(49, i, Isys_current, 5, 12);
  // i = i + 1;
  // Vsys端功率寄存器 0x74 75 76
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x74);
  HAL_Delay(1);
  buf_mid = I2C_reg_read(&hi2c1, IP2368_adr, 0x75);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x76);
  Vsys_pow = (buf_high << 16) | (buf_mid << 8) | buf_low;
  printf("Vsys power is: %dmW\n", Vsys_pow); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "Vsys_pow:    mW", 12);
  // OLED_ShowNum(49, i, Vsys_pow, 5, 12);
  // i = i + 1;
  // 输出电压0x52 53----------------------V
  buf_low = I2C_reg_read(&hi2c1, IP2368_adr, 0x52);
  HAL_Delay(1);
  buf_high = I2C_reg_read(&hi2c1, IP2368_adr, 0x53);
  Vsys_voltage = (buf_high << 8) | buf_low;
  printf("Vsys voltage is: %dmV\n", Vsys_voltage); // 以 10 进制格式打印
  // OLED_ShowString(0, i, "BUS_V:-    mV", 12);
  // OLED_ShowNum(49, i, Vsys_voltage, 5, 12);
  // i = i + 1;
  // 单节电池电压 0x02 Vset=N*10+4000 mV---------------------
  // 充电功率或电流设置 0x03 0x01[0]=0 Iset=N*100 mA  0x01[0]=1 Pmax=N*1W (max 100W)----------------------
  // 电池容量设置 0x04 FCAP=N*200 mAh----------------------
  // NTC电压 0x78 0x79----------------------
  // NTC电流 0x77 [7]=0 20uA [7]=1 80uA----------------------

  // return bat_soc;
}

// read NTC tem  --

// read Charge current/voltage


/**
 * @brief  读取传感器MXC4005XC的寄存器值并打印出来
 * 
 * @param  parameter1 描述参数1的含义。
 * @param  parameter2 描述参数2的含义。
 * @return 返回值的类型和描述。
 * 
 * @note   任何需要注意的事项。
 * @retval 详细描述返回值的含义（可选）。
 * @exception 可能引发的异常情况（如果适用）。
 */
void ThreeAxis_reg_read(void)
{
  for (uint8_t reg = 0x00; reg <= 0x0F; reg++)
  {
    I2C_reg_read_printf(&hi2c2, ThreeAxis_adr, reg); /* code */
  }
}


/**
 * @brief  lcd亮灭程序控制并计数，控制上电使能脚。
 * 
 * @param  hightime 高电平时间。
 * @param  lowtime  低电平时间。
 * @return null。
 * 
 * @note   任何需要注意的事项。
 * @retval 详细描述返回值的含义（可选）。
 * @exception 可能引发的异常情况（如果适用）。
 */
void LCD_test(uint8_t hightime, uint8_t lowtime)
{
  uint16_t test_LCD_number = 0;
  while (1)
  {
    test_LCD_number = test_LCD_number + 1;
    printf("Screen up num: %d \r\n", test_LCD_number);
    HAL_GPIO_WritePin(MCU_MOSCHA_EN_GPIO_Port, MCU_MOSCHA_EN_Pin, GPIO_PIN_SET);
    printf("Set MCU_MOSCHA_EN_Pin 1(high): %d s!\r\n", hightime);
    HAL_Delay(hightime * 1000);
    HAL_GPIO_WritePin(MCU_MOSCHA_EN_GPIO_Port, MCU_MOSCHA_EN_Pin, GPIO_PIN_RESET);
    printf("Set MCU_MOSCHA_EN_Pin 0(low): %d s!\r\n", lowtime);
    HAL_Delay(lowtime * 1000);
  }
}


/**
 * @brief  设置219红外模组的寄存器
 * 
 * @param  parameter1 描述参数1的含义。
 * @param  parameter2 描述参数2的含义。
 * @return 返回值的类型和描述。
 * 
 * @note   任何需要注意的事项。
 * @retval 详细描述返回值的含义（可选）。
 * @exception 可能引发的异常情况（如果适用）。
 */
//void IR219_set(void)
//{
//  printf("Set these IR219 reg values:\r\n");
//  I2C_Write(&hi2c1, IR219_adr, 0x00, 0xF0);
//  HAL_Delay(100);
//  I2C_reg_read_printf(&hi2c1, IR219_adr, 0x00);
//  //--set 0x04--------------------------------
//  I2C_Write(&hi2c1, IR219_adr, 0x04, 0xA0);
//  HAL_Delay(100);
//  I2C_reg_read_printf(&hi2c1, IR219_adr, 0x04);
//  //--set 0x05--------------------------------
//  I2C_Write(&hi2c1, IR219_adr, 0x05, 0x00);
//  HAL_Delay(100);
//  I2C_reg_read_printf(&hi2c1, IR219_adr, 0x05);
//  //--set 0x06--------------------------------
//  I2C_Write(&hi2c1, IR219_adr, 0x06, 0xFF);
//  HAL_Delay(100);
//  I2C_reg_read_printf(&hi2c1, IR219_adr, 0x06);
//  //--set 0x07--------------------------------
//  I2C_Write(&hi2c1, IR219_adr, 0x07, 0x11);
//  HAL_Delay(100);
//  I2C_reg_read_printf(&hi2c1, IR219_adr, 0x07);
//  //--set 0x08--------------------------------
//  I2C_Write(&hi2c1, IR219_adr, 0x08, 0x3C);
//  HAL_Delay(100);
//  I2C_reg_read_printf(&hi2c1, IR219_adr, 0x08);
//}

/**
 * @brief  在指�? I2C 设备的寄存器中写入数�?
 * @param  hi2c: 指向 I2C 句柄的指针，用于指定 I2C 通道		//to be define
 * @param  DevAddress: I2C 设备地址
 * @param  RegAddress: 要写入的寄存器地�?
 * @param  pData: 指向要写入的数据缓冲区的指针
 * @param  Size: 要写入的数据大小
 * @retval HAL 状�??
 */
void I2C_reg_read_printf(I2C_HandleTypeDef *hi2c, uint8_t i2c_adr, uint8_t reg_adr)
{
  uint8_t reg_value = {0};
  HAL_I2C_Mem_Read(hi2c, i2c_adr << 1, reg_adr, I2C_MEMADD_SIZE_8BIT, &reg_value, 1, HAL_MAX_DELAY);
  printf("Read Reg 0x%02X: 0x%02X\r\n", reg_adr, reg_value);
}

uint8_t I2C_reg_read(I2C_HandleTypeDef *hi2c, uint8_t i2c_adr, uint8_t reg_adr)
{
  uint8_t reg_value = {0};
  HAL_I2C_Mem_Read(hi2c, i2c_adr << 1, reg_adr, I2C_MEMADD_SIZE_8BIT, &reg_value, 1, HAL_MAX_DELAY);
  //  printf("Read Reg 0x%02X: 0x%02X\r\n", reg_adr, reg_value);
  return reg_value;
}

/**
 * @brief	 向I2C从机写数据
 * @param  hi2c: 指向 I2C 句柄的指针，用于指定 I2C 通道
 * @param  i2c_adr: I2C 设备地址
 * @param  reg_adr: 要写入的寄存器地址
 * @param  reg_data: 要写入的数据
 * @retval null
 */
void I2C_Write(I2C_HandleTypeDef *hi2c, uint16_t i2c_adr, uint16_t reg_adr, uint8_t reg_data)
{
  // 直接使用 HAL_I2C_Mem_Write 函数
  if (HAL_I2C_Mem_Write(hi2c, i2c_adr << 1, reg_adr, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, HAL_MAX_DELAY) != HAL_OK)
  {
    // 写操作失败处理
    printf("I2C Write Error\r\n");
  }
  else
  {
    // 写操作成功
    printf("I2C Write Success:Reg 0x%02X: 0x%02X\r\n", reg_adr, reg_data);
  }
}

/**
 * @brief		上位机串口发送指令，单片机执行
 * @param  hi2c: 指向 I2C 句柄的指针，用于指定 I2C 通道		//to be define
 * @param  DevAddress: I2C 设备地址
 * @param  RegAddress: 要写入的寄存器地�?
 * @param  pData: 指向要写入的数据缓冲区的指针
 * @param  Size: 要写入的数据大小
 * @retval HAL 状�??
 */
void process_command(char *cmd)
{
  rtc_time current_time; // 创建 rtc_time 结构体实例
  if (strcmp(cmd, "CMD_LED_ON") == 0)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET); // 点亮 LED
  }
  else if (strcmp(cmd, "CMD_LED_OFF") == 0)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET); // 关闭 LED
  }
  else if (strcmp(cmd, "CMD_READ_SENSOR") == 0)
  {
    ThreeAxis_reg_read();
  }
  else if (strcmp(cmd, "CMD_Read_I2C1") == 0)
  {
    I2C_ADR_SCAN(1); /* code */
  }
  else if (strcmp(cmd, "CMD_Read_I2C2") == 0)
  {
    I2C_ADR_SCAN(2); /* code */
  }
  else if (strcmp(cmd, "read_ip2368") == 0)
  {
    IP2368_reg_read();
  }
  else if (strcmp(cmd, "read_rtc") == 0)
  {
    RTC_reg_read();
  }
  else if (strcmp(cmd, "RTC_GetDateTime") == 0)
  {
    RTC_GetDateTime(&current_time);
  }

  else if (strcmp(cmd, "read_bat") == 0)
  {
    read_BAT_SOC();
  }
  else if (strcmp(cmd, "reboot") == 0)
  {
    NVIC_SystemReset();
  }
  else if (strcmp(cmd, "CMD_READ_IR219") == 0)
  {
    IR219_reg_read();
  }
  else if (strncmp(cmd, "CMD_SET_PWM", 11) == 0)
  {
    int pwm_value = atoi(cmd + 12);                          // 提取 PWM 值
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pwm_value); // 设置 PWM 占空比
  }
  else if (strcmp(cmd, "help") == 0)
  {
    print_cmd_help();
  }
  else
  {
    // 未知指令
    printf("ERROR: Unknown Command!! \n You can input help to show the commod!\r\n");
  }
}

/* print_cmd_help();函数实现
 * leds <value>     0x0：all on, 0xFF：all off
 * seti2c <hic> <reg_adr> <reg_value>
 * readi2c <hic> <reg_adr> <reg_value>
 * readi2cdev <hic>
 * readir219
 * readthreeAxis
 *
 * */
void print_cmd_help(void)
{
  printf("reboot          to reboot the system!\r\n");
  printf("CMD_Read_I2Cx   to scan i2c device.\r\n");
  printf("CMD_READ_SENSOR to read threeAxis regs values.\r\n");
  printf("CMD_READ_IR219  to read the IR219 reg values.\r\n");
  printf("read_rtc        to read the rtc reg values.\r\n");
  printf("read_ip2368     to read the ip2368 reg values.\r\n");
  printf("CMD_SET_PWM     to be define...\r\n");
  printf("CMD_LED_ON/OFF  to be define...\r\n");
}

// Hex转换为字符串
void HexToString(uint32_t hexValue, char *strBuffer, size_t bufferSize)
{
  snprintf(strBuffer, bufferSize, "0x%X", hexValue);
}
// BCD 转换为十进制函数
uint8_t bcd_to_decimal(uint8_t bcd_value)
{
  return ((bcd_value >> 4) * 10) + (bcd_value & 0x0F);
}
// 十进制转换为BCD 函数
uint8_t decimal_to_bcd(uint8_t val)
{
  return ((val / 10 * 16) + (val % 10));
}
/* 中断回调函数 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    /* 判断是哪个串口触发的中断 */
    if(huart ->Instance == USART1)
    {
		//调用shell处理数据的接口
		shellHandler(&shell, recv_buf);
		//使能串口中断接收
		HAL_UART_Receive_IT(&huart1, (uint8_t*)&recv_buf, 1);
    }
}
/*-------------------在这之前写代码----------------------*/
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
  if (htim->Instance == TIM6) {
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
