// bsp_mecanum_wheel.c

#include "bsp_mecanum_wheel.h"
#include <math.h> // 引入数学库以使用 M_PI

// 定义机器人参数

void car_motion(int Vx, int Vy, int W, int *wheel_speeds, int Acc)
{
    int V1 = Vx + Vy - (int)((LY + LX) * W * M_PI); // 将角度转换为弧度
    int V2 = Vx - Vy + (int)((LY + LX) * W * M_PI); // 将角度转换为弧度
    int V3 = Vx + Vy + (int)((LY + LX) * W * M_PI); // 将角度转换为弧度
    int V4 = Vx - Vy - (int)((LY + LX) * W * M_PI); // 将角度转换为弧度

    // 将线速度转换为轮子的角速度
    wheel_speeds[0] = V1 / RADIUS;
    wheel_speeds[1] = V2 / RADIUS;
    wheel_speeds[2] = V3 / RADIUS;
    wheel_speeds[3] = V4 / RADIUS;

    // 根据速度正负调整方向标记
    int direction1 = wheel_speeds[0] >= 0 ? 1 : 0;
    int direction2 = wheel_speeds[1] >= 0 ? 1 : 0;
    int direction3 = wheel_speeds[2] >= 0 ? 1 : 0;
    int direction4 = wheel_speeds[3] >= 0 ? 1 : 0;
//    Beep_On_Time(50);
//    // 使用传入的加速度参数调用 Emm_V5_Vel_Control
//    HAL_Delay(20);
//    Beep_Timeout_Close_Handle();
    Emm_V5_Vel_Control(1, direction1, abs(wheel_speeds[0]), Acc, 1);
    HAL_Delay(20);
    Emm_V5_Vel_Control(2, direction2, abs(wheel_speeds[1]), Acc, 1);
    HAL_Delay(20);
    Emm_V5_Vel_Control(3, direction3, abs(wheel_speeds[2]), Acc, 1);
    HAL_Delay(20);
    Emm_V5_Vel_Control(4, direction4, abs(wheel_speeds[3]), Acc, 1);
    HAL_Delay(20);
    Emm_V5_Synchronous_motion(0);
}
