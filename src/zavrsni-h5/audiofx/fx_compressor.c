//
// Created by lovro on 12.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "fx_compressor.h"

void Fx_CompressorInstance_Init(Fx_CompressorInstance *instance, f32 thresholdDb, f32 ratio, f32 gainDb)
{
    Fx_CompressorSetThresholdDb(instance, thresholdDb);
    Fx_CompressorSetGainDb(instance, gainDb);

    instance->ratio = ratio;
}

void Fx_Compressor(Fx_CompressorInstance *instance)
{
    f32 thr  = instance->thresholdLin;
    f32 gain = instance->gainLin;
    
    f32 invRatio = 1.0F / instance->ratio;

    for (int i = 0; i < DSP_CHUNK_SIZE; ++i)
    {
        f32 sample = DSP_WorkBuf[i];
        f32 sampleAbs = fabsf(sample);

        if (sampleAbs >= thr)
        {
            f32 limited = thr + (sampleAbs - thr) * invRatio;
            
            // if sample was negative, make limited negative and vice versa
            sample = copysignf(limited, sample);
        }

        sample *= gain;

        DSP_WorkBuf[i] = sample;
    }
}
