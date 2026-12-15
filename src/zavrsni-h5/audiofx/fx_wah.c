//
// Created by lovro on 15.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "fx_wah.h"

static void Fx_WahBandSetFrequency(Fx_WahInstance *instance, u16 freq);

void Fx_WahInstance_Init(Fx_WahInstance *instance)
{
    Fx_WahFilterState *fs = &instance->filterState;

    Fx_WahBandSetWah(instance, 0.5F);

    for (int i = 0; i < 3; ++i)
    {
        fs->x[i] = fs->y[i] = 0;
    }
}

/*
 * SOURCES:
 * - (15.12.2026.) https://en.wikipedia.org/wiki/Digital_biquad_filter
 */

void Fx_Wah(Fx_WahInstance *instance)
{
    Fx_WahFilterState *fsPtr = &instance->filterState;
    Fx_WahFilterState  fs    = *fsPtr;

    f32 a0 = fs.a[0];
    f32 a1 = fs.a[1];
    f32 a2 = fs.a[2];

    f32 b0 = fs.b[0];
    f32 b1 = fs.b[1];
    f32 b2 = fs.b[2];

    f32 xn  = fs.x[0];
    f32 xn1 = fs.x[1];
    f32 xn2 = fs.x[2];

    f32 yn  = fs.y[0];
    f32 yn1 = fs.y[1];
    f32 yn2 = fs.y[2];

    for (int j = 0; j < DSP_CHUNK_SIZE; ++j)
    {
        xn2 = xn1;
        xn1 = xn;
        xn  = DSP_WorkBuf[j];

        yn2 = yn1;
        yn1 = yn;

        f32 suma = a0 * xn + a1 * xn1 + a2 * xn2;
        f32 sumb = b1 * yn1 + b2 * yn2;

        yn = b0 * (suma + sumb) * FX_WAH_GAIN;

        DSP_WorkBuf[j] = yn;
    }

    fsPtr->x[0] = xn;
    fsPtr->x[1] = xn1;
    fsPtr->x[2] = xn2;

    fsPtr->y[0] = yn;
    fsPtr->y[1] = yn1;
    fsPtr->y[2] = yn2;
}

void Fx_WahBandSetWah(Fx_WahInstance *instance, f32 wah)
{
    u16 freq = (u16) (FX_WAH_F0 + (FX_WAH_F1 - FX_WAH_F0) * wah);
    Fx_WahBandSetFrequency(instance, freq);
}

/*
 * SOURCES:
 * - (15.12.2026.) https://webaudio.github.io/Audio-EQ-Cookbook/audio-eq-cookbook.html (21, BPF const. 0 dB peak gain)
 */

void Fx_WahBandSetFrequency(Fx_WahInstance *instance, u16 freq)
{
    Fx_WahFilterState *fs = &instance->filterState;

    f32 w = M_2PI_F * (f32) freq / SAMPLE_RATE;

    f32 sinw = sinf(w);
    f32 cosw = cosf(w);

    f32 a = sinw / (2.0F * FX_WAH_Q);

    fs->b[0] = a;
    fs->b[1] = 0.0F;
    fs->b[2] = -a;

    fs->a[0] = 1 + a;
    fs->a[1] = -2.0F * cosw;
    fs->a[2] = 1.0F - a;

    fs->x[1] = fs->x[2] = 0.0F;
    fs->y[1] = fs->y[2] = 0.0F;
}
