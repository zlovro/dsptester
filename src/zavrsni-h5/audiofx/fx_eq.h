//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_EQ_H
#define FX_EQ_H

#include <types.h>
#include <ui/ui_control.h>

#define PEDAL_FX_EQ_F0 50
#define PEDAL_FX_EQ_F1 6250
#define PEDAL_FX_EQ_BAND_COUNT 4

static_assert(PEDAL_FX_EQ_BAND_COUNT <= UICONTORL_PEDAL_MAX_CONTROLS);

#define PEDAL_FX_EQ_DEFAULT_Q 2.0F
#define PEDAL_FX_EQ_DEFAULT_GAIN DB_0

typedef pstruct Fx_EqBand
{
    f32 q;
    f32 gain;

    f32 a[3];
    f32 b[3];

    // inputs, outputs
    f32 x[3], y[3];

    u16 freq;

    char freqLabel[PEDAL_FX_EQ_BAND_COUNT];
} Fx_EqBand;

typedef pstruct Fx_EqInstance
{
    Fx_EqBand bands[PEDAL_FX_EQ_BAND_COUNT];
} Fx_EqInstance;

extern void Fx_EqInstance_Init(Fx_EqInstance *instance);
extern void Fx_Eq(Fx_EqInstance *instance);

extern void Fx_EqBandUpdate(Fx_EqBand *band, u16 freq, f32 gain, f32 q);
extern void Fx_EqBandRecalculate(Fx_EqBand *band);

#endif //FX_EQ_H
