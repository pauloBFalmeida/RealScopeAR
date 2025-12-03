#ifndef KALMAN_FILTER_H
#define KALMAN_FILTER_H

#pragma once

//----- variáveis globais do filtro -----
extern float x_angle;   // angle estimate (rad)
extern float y_angle;
extern float x_bias;    // gyro bias
extern float y_bias;
extern float P[2][2];   // covariance matrix

//----- tuning -----
extern float q_angle;   // process noise (angle)
extern float q_bias;    // process noise (bias)
extern float r_measure; // measurement noise

//----- função -----
float kalmanFilter(float newAngle, float newRate, float dt,
                   float &angle, float &bias);

#endif