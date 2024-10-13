/*
 * bsp_uart.h
 *
 *  Created on: Mar 4, 2022
 *      Author: Administrator
 */

#ifndef BSP_UART_H_
#define BSP_UART_H_
#define FIFO_SIZE 32 // 定义FIFO缓冲区的较大大小以适应不定长度的数据
#include <string.h>  // 为了使用memset
#include <stdbool.h>
#include <stdio.h>
#include "stdint.h"

void USART1_Init(void);
void USART1_Send_U8(uint8_t ch);
void USART1_Send_ArrayU8(uint8_t *BufferPtr, uint16_t Length);

void USART3_Init(void);
void USART3_Send_U8(uint8_t ch);
void USART3_Send_ArrayU8(uint8_t *BufferPtr, uint16_t Length);
void process_received_data(int16_t Vx, int16_t Vy, int16_t W, int16_t Acc);
void process_data_task();
// FIFO结构体定义
typedef struct
{
    uint8_t buffer[FIFO_SIZE]; // 存储数据的数组
    int head;                  // 指向下一个要写入的位置
    int tail;                  // 指向下一个要读出的位置
    int count;                 // 缓冲区中的数据数量
} FIFO_TypeDef;
#endif /* BSP_UART_H_ */
