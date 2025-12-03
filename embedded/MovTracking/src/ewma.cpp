#include "ewma.h"

float EWMA_ALPHA = 0.08f;   // ajuste entre 0.02 e 0.15

float x_filt = 0.0f;      // estado filtrado X
float y_filt = 0.0f;      // estado filtrado Y

float ewma(float input, float alpha, float &state)
{
    state += alpha * (input - state);
    return state;
}