/**
 * @file pid.h
 * @author Nguyễn Trường Giang
 * @brief Declare functions to set-up a PID module
 * @version 0.1
 * @date 2025-12-07
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef PID_H
#define PID_H
#include <stdint.h>

typedef struct {
    double kp, ki, kd;
    double T_sample;          // Sampling time
    double alpha;      // Filter coeff for D
    double limit_min;  // Saturation min
    double limit_max;  // Saturation max
    double kb;         // Anti-windup gain
	  double Ti;
} PID_t;

 void PID_Init(PID_t *pid, double kp, double ki, double kd, double Ts,double Ti,
              double alpha, double limit_min, double limit_max);
const uint16_t PI_Compute(PID_t *pid,const double DesireValue,const double CurrentValue);
#endif /* PID_H */