/**
 * @file hall_sensor.h
 * @author Nguyễn Trường Giang
 * @brief Declare functions to read and calculate speed from Hall Sensor
 * @version 0.1
 * @date 2025-12-07
 *
 * @copyright Copyright (c) 2025
 *
 */

#ifndef HALL_SENSOR_H
#define HALL_SENSOR_H

#include "stdint.h"

#define MAX_CNT 24
#define SAMPLING_TIME 0.02
#define PI 3.14159265359
#define VELOCITY_ERROR -1
#define ERROR_STEP -2

int8_t Read_Hall_Sensor(void);
int16_t Calculate_Vel_RPM(const uint8_t VelCnt);
double Calculate_Vel_Rads(const uint8_t VelCnt);
#endif /* HALL_SENSOR_H */