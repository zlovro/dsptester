//
// Created by lovro on 20/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "dsp.h"

#include <math.h>

#include "pedals/pedal_distorsion.h"

f32 DSP_WorkBuf[DSP_CHUNK_SIZE] = {};

void DSP_Init()
{
}

void DSP_Process()
{
    Pedal_Distorsion *ds = PEDAL_GET(Pedal_Distorsion, PEDAL_ID_DISTORSION, 0);

    // Fx_AA(&fir, DSP_WorkBuf, DSP_CHUNK_SIZE);

    ds->potDistorsion.value = 1.0F;
    ds->potGain.value       = 1.0F;

    Pedal_DistorsionProcessAudio(ds);
}
