//
// Created by lovro on 20/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "dsp.h"

#include <math.h>

#include "pedals/pedal_distorsion.h"
#include "screens/pedalboard.h"

f32 DSP_WorkBuf[DSP_CHUNK_SIZE] = {};

void DSP_Init()
{
}

void DSP_Process()
{
    u32 active = Pedalboard_ActivePreset->activePedals;
    if (!active)
    {
        return;
    }

    for (int i = 0; i < PEDALBOARD_PEDAL_COUNT; ++i)
    {
        // if i-th pedal is not active
        if (!(active >> i & 1))
        {
            continue;
        }

        Pedal_CommonData *pedal = Pedalboard_Pedals[i];
        if (!pedal)
        {
            continue;
        }

        Pedal_Blueprint *bp = Pedal_Registry[pedal->id].blueprint;

        bp->funcProcessAudio(pedal);
    }
}
