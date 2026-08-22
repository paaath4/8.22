/**
 * @file    motor_config.h
 * @brief   ZDrive 电机配置
 */
#ifndef MOTOR_CONFIG_H
#define MOTOR_CONFIG_H

#define USE_ZMDR 1

#define MOTOR_ZDRIVE_COUNT 2

#define DEG2N(deg) ((deg) / 360.0f)   
#define N2DEG(n)   ((n) * 360.0f)   

#endif /* MOTOR_CONFIG_H */
