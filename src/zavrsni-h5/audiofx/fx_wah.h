//
// Created by lovro on 15.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_WAH_H
#define FX_WAH_H

#include <dsp.h>

#define FX_WAH_Q 5.0F
#define FX_WAH_GAIN DB_6
#define FX_WAH_F0 250
#define FX_WAH_F1 4000

typedef pstruct Fx_WahFilterState
{
    f32 a[3];
    f32 b[3];

    // inputs, outputs
    f32 x[3], y[3];
} Fx_WahFilterState;

typedef pstruct Fx_WahInstance
{
    Fx_WahFilterState filterState;

    f32 wah;
} Fx_WahInstance;

void Fx_WahInstance_Init(Fx_WahInstance *instance);
void Fx_Wah(Fx_WahInstance *instance);

void Fx_WahBandSetWah(Fx_WahInstance *instance, f32 wah);

#endif //FX_WAH_H
