//
// Created by lovro on 04/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_XPASS_H
#define FX_XPASS_H

#include <types.h>
#include "fx_fir.h"

typedef struct Fx_LowpassInstance
{
    f32 alpha;
    f32 prevState;
} Fx_LowpassInstance;

extern void Fx_LowpassInstance_Init(Fx_LowpassInstance *instance, f32 cutoff);
extern void Fx_Lowpass(Fx_LowpassInstance *instance);

typedef struct Fx_HighpassInstance
{
    f32 alpha;
    f32 prevStateX, prevStateY;
} Fx_HighpassInstance;

extern void Fx_HighpassInstance_Init(Fx_HighpassInstance *instance, f32 cutoff);
extern void Fx_Highpass(Fx_HighpassInstance *instance);

#define PEDAL_FX_AA_TAPCOUNT 63

// FIR instance used. not a typo
extern void Fx_AAInstance_Init(Fx_FIRInstance* instance, f32 *state);
extern void Fx_AA(Fx_FIRInstance* instance);

#endif //FX_XPASS_H
