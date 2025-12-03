#include "kalmanFilter.h"
// #include <cmath>

//----------- definições (uma única vez) -----------
float x_angle = 0.0f;
float y_angle = 0.0f;
float x_bias  = 0.0f;
float y_bias  = 0.0f;
float P[2][2] = { {1.0f, 0.0f}, {0.0f, 1.0f} }; // Error covariance matrix


// Kalman filter tuning parameters
// Adjust these for different levels of noise filtering and responsiveness

// Quick and Less Smooth Response
float q_angle = 0.01;    // Trust new angle estimates more
float q_bias = 0.01;     // Faster correction of gyroscope drift
float r_measure = 0.01;  // Trust sensor readings more (less smoothing)

// // Alternative: Optimum Response
// const float q_angle = 0.001; // Process noise
// const float q_bias = 0.003;
// const float r_measure = 0.03; // Measurement noise

// // Alternative: Slow and smooth response
// float q_angle = 0.0001;   // Trust new angle estimates more
// float q_bias = 0.0005;    // Faster correction of gyroscope drift
// float r_measure = 0.05;   // Trust sensor readings more (less smoothing)

//----------- corpo do filtro ----------------------
float kalmanFilter(float newAngle, float newRate, float dt,
                   float &angle, float &bias) {
  float rate = newRate - bias;  // Remove bias from gyroscope rate
  angle += dt * rate;  // Estimate new angle

  // Update estimation error covariance
  P[0][0] += dt * (dt * P[1][1] - P[0][1] - P[1][0] + q_angle);
  P[0][1] -= dt * P[1][1];
  P[1][0] -= dt * P[1][1];
  P[1][1] += q_bias * dt;

  // Compute Kalman gain
  float S = P[0][0] + r_measure;
  float K[2] = { P[0][0] / S, P[1][0] / S };

  // Update estimates with measurement
  float y = newAngle - angle;
  angle += K[0] * y;
  bias += K[1] * y;

  // Update error covariance matrix
  P[0][0] -= K[0] * P[0][0];
  P[0][1] -= K[0] * P[0][1];
  P[1][0] -= K[1] * P[0][0];
  P[1][1] -= K[1] * P[0][1];

  return angle;  // Return the filtered angle
}