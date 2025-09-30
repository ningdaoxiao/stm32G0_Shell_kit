// -*- coding: utf-8 -*-
/**
 * @file shell_port.c
 * @author Letter (NevermindZZT@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2019-02-22
 * 
 * @copyright (c) 2019 Letter
 * 
 */

#include "shell.h"
#include "main.h"
#include "usart.h"
#include "shell_port.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* 1. 创建shell对象，开辟shell缓冲区 */
Shell shell;
char shell_buffer[512];

static SemaphoreHandle_t shellMutex;

/* 2. 自己实现shell写函数 */

//shell写函数原型：typedef void (*shellWrite)(const char);
short userShellWrite(char *data, unsigned short len)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)data, len, 0x1FF);
    return len;
}
/**
 * @brief 用户shell读
 * 
 * @param data 数据
 * @param len 数据长度
 * 
 * @return short 实际读取到
 */
short userShellRead(char *data, unsigned short len)
{
    if(HAL_UART_Receive(&huart1, (uint8_t *)data, len, 0xFFFF) != HAL_OK)
    {
        return 0;
    }
    else
    {
        return 1;
    }
    //return HAL_UART_Receive(&huart7, (uint8_t *)data, len, 0);
}

/**
 * @brief 用户shell上锁
 * 
 * @param shell shell
 * 
 * @return int 0
 */
int userShellLock(Shell *shell)
{
    xSemaphoreTakeRecursive(shellMutex, portMAX_DELAY);
    return 0;
}

/**
 * @brief 用户shell解锁
 * 
 * @param shell shell
 * 
 * @return int 0
 */
int userShellUnlock(Shell *shell)
{
    xSemaphoreGiveRecursive(shellMutex);
    return 0;
}

/* 3. 编写初始化函数 */
void userShellInit(void)
{
    shellMutex = xSemaphoreCreateMutex();

    shell.write = userShellWrite;
    shell.read = userShellRead;
    shell.lock = userShellLock;
    shell.unlock = userShellUnlock;
    shellInit(&shell, shell_buffer, 512);
    xTaskCreate(shellTask, "shell", 256, &shell, 5, NULL);
}

//signed char shellRead(char *data)
//{
//    return serialReceive(&debugSerial, (uint8_t *)data, 1, 0) == 1 ? 0 : -1;
//}

//void shellWrite(const char data)
//{
//    serialTransmit(&debugSerial, (uint8_t *)&data, 1, 0xFF);
//}
