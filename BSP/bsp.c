#include "bsp.h"
#include <string.h>
// LED显示当前运行状态，每10毫秒调用一次，LED灯每200毫秒闪烁一次。
// The LED displays the current operating status, which is invoked every 10 milliseconds, and the LED blinks every 200 milliseconds.
int enable_beep = 0;
static void Bsp_Led_Show_State_Handle(void)
{
	static uint8_t led_count = 0;
	led_count++;
	if (led_count > 20)
	{
		led_count = 0;
		LED_TOGGLE();
	}
}

// The peripheral device is initialized  外设设备初始化
void Bsp_Init(void)
{
	Beep_On_Time(50);
	USART1_Init();
	USART3_Init();
}

// main.c中循环调用此函数，避免多次修改main.c文件。
// This function is called in a loop in main.c to avoid multiple modifications to the main.c file
void Bsp_Loop(void)
{

	// Detect button down events   检测按键按下事件
	if (enable_beep)
	{
		Beep_On_Time(50);
		int wheel_speeds[4]; // 存储每个轮子的速度

		// 设置机器人的速度和旋转速度
		int Vx = 10;  // 前后方向速度，单位：米/秒
		int Vy = 0;	  // 左右方向速度，单位：米/秒
		int W = 0;	  // 旋转速度，单位：弧度/秒
		int Acc = 10; // 加速度，单位：米/秒^2

		// 计算每个轮子的角速度
		car_motion(Vx, Vy, W, wheel_speeds, Acc);

		//		// 输出每个轮子的速度
		//		for (int i = 0; i < 4; i++)
		//		{
		//			printf("Wheel %d speed: %d rad/s\n", i + 1, wheel_speeds[i]);
		//		}
	}

	Bsp_Led_Show_State_Handle();
	// The buzzer automatically shuts down when times out   蜂鸣器超时自动关闭
	Beep_Timeout_Close_Handle();
}
void Task_Entity_Key(void)
{
	static int last_key_state = 0; // 上一次按键状态
	int current_key_state = Key1_State(1);

	if (current_key_state == KEY_PRESS && last_key_state == 0)
	{
		// 检测到按键的上升沿
		enable_beep = 1; // 设置标志以执行 Bsp_Loop 的内容
	}
	else if (current_key_state == 0 && last_key_state == KEY_PRESS)
	{
		// 检测到按键的下降沿
		enable_beep = 0; // 重置标志
	}

	last_key_state = current_key_state; // 更新按键状态
}
