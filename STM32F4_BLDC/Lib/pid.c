/**
 * @file pid.c
 * @author Nguyễn Trường Giang
 * @brief Define functions to set-up a PID module
 * @version 0.1
 * @date 2025-12-07
 *
 * @copyright Copyright (c) 2025
 *
 */
#include <stdint.h>
#include "pid.h"

 void PID_Init(PID_t *pid, double kp, double ki, double kd, double Ts,double Ti,
                            double alpha, double limit_min, double limit_max)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->T_sample = Ts;
    pid->alpha = alpha;
    pid->limit_min = limit_min;
    pid->limit_max = limit_max;
    pid->kb = 1 / pid->Ti;
}
const uint16_t PI_Compute(PID_t *pid,const double DesireValue,const double CurrentValue)
{
    static float ui_pre=0.0, ereset=0.0;
    float err, up, ui;
    int uout=0, uout_hat=0;

    err = DesireValue - CurrentValue;
    up = pid->kp * err;
    ui = ui_pre + pid->ki * pid->T_sample * err;
    uout=(uint16_t)(ui+up);
    if(uout>pid->limit_max)
    {
            uout_hat = pid->limit_max;
    }
    else if(uout< pid->limit_min)
    {
            uout_hat = pid->limit_min;
    }
    else
    {
            uout_hat=uout;
    }
    /* Anti-windup (back-calculation) */
    ereset = uout - uout_hat;
    ui = ui_pre + pid->ki * pid->T_sample * err +  pid->kb * ereset;
    ui_pre = ui;
    return uout_hat;
}