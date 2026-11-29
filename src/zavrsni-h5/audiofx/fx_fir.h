//
// Created by lovro on 05/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_FIR_H
#define FX_FIR_H

#include <types.h>

typedef struct
{
    f32 *coeffs;
    int  nCoeff;
    f32 *state;
    int  head;
} Fx_FIRInstance;

extern void Fx_FIRInstance_Init(Fx_FIRInstance *instance, f32 *coeffs, int nCoeff, f32 *state);
extern void Fx_FIR(Fx_FIRInstance *instance);

#endif //FX_FIR_H
