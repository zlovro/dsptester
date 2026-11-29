//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "fx_volume.h"

#include "dsp.h"

void Fx_VolumeInstance_Init(Fx_VolumeInstance *instance, f32 volume)
{
    instance->volume = volume;
}

void Fx_Volume(Fx_VolumeInstance *instance)
{
    f32 vol = instance->volume;

    for (int i = 0; i < DSP_CHUNK_SIZE; ++i)
    {
        DSP_WorkBuf[i] *= vol;
    }
}
