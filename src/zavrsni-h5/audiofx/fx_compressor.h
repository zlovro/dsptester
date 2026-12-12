//
// Created by lovro on 12/12/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_COMPRESSOR_H
#define FX_COMPRESSOR_H

#include <math.h>

#include "dsp.h"
#include "types.h"

typedef struct Fx_CompressorInstance
{
    f32 thresholdLin;
    f32 thresholdDb;

    f32 ratio;

    f32 gainLin;
    f32 gainDb;
} Fx_CompressorInstance;

void Fx_CompressorInstance_Init(Fx_CompressorInstance *instance, f32 thresholdDb, f32 ratio, f32 gainDb);
void Fx_Compressor(Fx_CompressorInstance *instance);

static inline void Fx_CompressorSetThresholdDb(Fx_CompressorInstance *instance, f32 thresholdDb)
{
    instance->thresholdDb = thresholdDb;
    instance->thresholdLin = DSP_DbToLin(thresholdDb);
}

static inline void Fx_CompressorSetGainDb(Fx_CompressorInstance *instance, f32 gainDb)
{
    instance->gainDb = gainDb;
    instance->gainLin = DSP_DbToLin(gainDb);
}
#endif //FX_COMPRESSOR_H
