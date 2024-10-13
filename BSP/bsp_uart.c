/*
 * bsp_uart.c
 *
 *  Created on: Mar 4, 2022
 *      Author: Administrator
 */

#include "bsp_uart.h"
#include "bsp.h"
#include "bsp_mecanum_wheel.h"
#define ENABLE_UART_DMA 1
#define BUFFER_SIZE 32
uint8_t RxBuffer[BUFFER_SIZE];
uint8_t RxIndex = 0;
uint8_t RxTemp = 0;
FIFO_TypeDef Rx_FIFO; // 创建一个FIFO实例

// 初始化FIFO
void FIFO_Init(FIFO_TypeDef *f)
{
    f->head = 0;
    f->tail = 0;
    f->count = 0;
}

// 向FIFO中写入数据
bool FIFO_Put(FIFO_TypeDef *f, uint8_t data)
{
    if (f->count < FIFO_SIZE)
    {
        f->buffer[f->head] = data;
        f->head = (f->head + 1) % FIFO_SIZE;
        f->count++;
        return true;
    }
    else
    {
        return false; // FIFO已满
    }
}

// 从FIFO中读出数据
bool FIFO_Get(FIFO_TypeDef *f, uint8_t *data)
{
    if (f->count > 0)
    {
        *data = f->buffer[f->tail];
        f->tail = (f->tail + 1) % FIFO_SIZE;
        f->count--;
        return true;
    }
    else
    {
        return false; // FIFO为空
    }
}

void handle_fifo_overflow()
{
    // 这里可以添加具体的溢出处理逻辑
    FIFO_Init(&Rx_FIFO); // 重置FIFO为初始状态
    printf("FIFO Overflow! FIFO has been reset.\n");
}

void USART1_Init(void)
{
    HAL_UART_Receive_IT(&huart1, (uint8_t *)&RxTemp, 1);
}
void USART1_Send_U8(uint8_t ch)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
}
void USART1_Send_ArrayU8(uint8_t *BufferPtr, uint16_t Length)
{
#if ENABLE_UART_DMA
    HAL_UART_Transmit_DMA(&huart3, BufferPtr, Length);
#else
    while (Length--)
    {
        USART1_Send_U8(*BufferPtr);
        BufferPtr++;
    }
#endif
}

void USART3_Init(void)
{
    HAL_UART_Receive_IT(&huart3, (uint8_t *)&RxTemp, 1);
}
void USART3_Send_U8(uint8_t ch)
{
    HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, 0xFFFF);
}
void USART3_Send_ArrayU8(uint8_t *BufferPtr, uint16_t Length)
{
    // #if ENABLE_UART_DMA
    //     HAL_UART_Transmit_DMA(&huart3, BufferPtr, Length);
    // #else
    while (Length--)
    {
        USART3_Send_U8(*BufferPtr);
        //        printf("BufferPtr: %d\n", *BufferPtr);
        BufferPtr++;
    }
    // #endif
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        if (!FIFO_Put(&Rx_FIFO, RxTemp))
        {
            handle_fifo_overflow(); // 处理FIFO溢出
        }

        HAL_UART_Receive_IT(&huart1, (uint8_t *)&RxTemp, 1); // 继续接收数据
    }
}

void process_data_task()
{
    uint8_t data;
    static uint8_t frame[128];
    static int frame_index = 0;
    static bool in_frame = false;

    while (FIFO_Get(&Rx_FIFO, &data))
    {
        if (data == 0xAA)
        { // 帧头
            frame_index = 0;
            in_frame = true;
        }

        if (in_frame)
        {
            frame[frame_index++] = data;
        }

        if (data == 0x7B && in_frame)
        { // 帧尾
            // 处理帧数据
            if (frame[1] == 0x0A)
            {
                // 解析 x 轴速度
                int16_t Vx = frame[3] * 10;
                if (frame[2] == 0x00) // 方向为负
                {
                    Vx = -Vx;
                }

                // 解析 y 轴速度
                int16_t Vy = frame[5] * 10;
                if (frame[4] == 0x00) // 方向为负
                {
                    Vy = -Vy;
                }

                // 解析 w 轴速度
                int16_t W = frame[7] * 10;
                if (frame[6] == 0x00) // 方向为负
                {
                    W = -W;
                }

                // 解析加速度
                int16_t Acc = frame[8] * 10;

                // 处理接收到的数据
                process_received_data(Vx, Vy, W, Acc);
            }
            in_frame = false;
        }
    }
}
void process_received_data(int16_t Vx, int16_t Vy, int16_t W, int16_t Acc)
{
    int wheel_speeds[4];
    car_motion(Vx, Vy, W, wheel_speeds, Acc); // 调用麦克纳姆轮控制函数，传递加速度
}
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */
PUTCHAR_PROTOTYPE
{
    /* Place your implementation of fputc here */
    /* e.g. write a character to the EVAL_COM1 and Loop until the end of transmission */
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}
