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

#define PULSE_PER_ROUND  (24U)
#define PI               (3.14159265359)
#define MAX_TICKS        (1000000U)
#define VELOCITY_ERROR   (0U)
#define ERROR_STEP       (0U)

uint8_t Read_Hall_Sensor(void);
uint16_t Calculate_Vel_RPM(const uint32_t ticks);
float Calculate_Vel_Rads(const uint32_t ticks);
#endif /* HALL_SENSOR_H */