// inverse_kinematics.h
#include "Emm_V5.h"
#include "bsp.h"
#include <stdlib.h> // 引入标准库以使用 abs 函数
#ifndef BSP_MECANUM_WHEEL_H
#define BSP_MECANUM_WHEEL_H
#define RADIUS 0.38 // 轮子半径，单位：米
#define LX 0.24     // 左右轮距的一半，单位：米
#define LY 0.22     // 前后轮距的一半，单位：米
// 函数声明
void car_motion(int Vx, int Vy, int W, int *wheel_speeds, int Acc);

#endif
