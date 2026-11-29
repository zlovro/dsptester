//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_NOISEGATE_H
#define FX_NOISEGATE_H

#include <math.h>

#include "dsp.h"
#include "types.h"
#include "fx_mrms.h"

typedef struct Fx_NoiseGateInstance
{
    Fx_MovingRMSInstance mrms;

    f32 thresholdSq;
    f32 holdTimeS;

    f32 attackCoeff;
    f32 releaseCoeff;

    f32 attackCounter;
    f32 releaseCounter;

    f32 smoothedGain;
} Fx_NoiseGateInstance;

extern void Fx_NoiseGateInstance_Init(Fx_NoiseGateInstance *instance, f32 threshold, f32 attackTimeMs, f32 releaseTimeMs, f32 holdTimeMs);
extern void Fx_NoiseGate(Fx_NoiseGateInstance *instance);

static inline void Fx_NoiseGateSetAttackRelease(Fx_NoiseGateInstance *instance, f32 attackMs, f32 releaseMs)
{
    instance->attackCoeff  = expf(-2197.22457734f / (SAMPLE_RATE * attackMs));
    instance->releaseCoeff = expf(-2197.22457734f / (SAMPLE_RATE * releaseMs));
}
#endif //FX_NOISEGATE_H
