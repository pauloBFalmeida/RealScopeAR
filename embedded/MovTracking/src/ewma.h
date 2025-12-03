#ifndef EWMA_FILTER_H
#define EWMA_FILTER_H

#pragma once

extern float EWMA_ALPHA;   // ajuste entre 0.02 e 0.15
extern float x_filt;      // estado filtrado X
extern float y_filt;      // estado filtrado Y

// alpha = 0 -> máxima suavização
// alpha = 1 -> sem suavização
float ewma(float input, float alpha, float &state);

#endif