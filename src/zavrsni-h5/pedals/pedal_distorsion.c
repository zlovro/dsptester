//
// Created by lovro on 19/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include <math.h>

#include "pedal_distorsion.h"
#include "dsp.h"
#include "iohelper.h"
#include <ui/ui_common_pedal.h>

static Pedal_UI_DefaultEditScreen Screen;

void Pedal_DistorsionInit(Pedal_Distorsion *fx)
{
    Fx_DistorsionInstance_Init(&fx->fxInstance, DB_20, 0.5F, 1.0F);

    Pedal_UI_DefaultEditScreen_Init(&Screen, fx->pots, ARRAY_CNT(fx->pots), "GAIN", "DIST", "VOL");

    // for (int i = 0; i < PEDAL_DISTORSION_AA_COUNT; ++i)
    // {
    //     f32 *state = fx->aaStates[i];
    //     Fx_AAInstance_Init(fx->aaFirs + i, state);
    // }
    //
    // for (int i = 0; i < PEDAL_DISTORSION_HIPASS_COUNT; ++i)
    // {
    //     Fx_HighpassInstance_Init(fx->hipass + i, 100.0F);
    // }
}

void Pedal_DistorsionDraw(Pedal_Distorsion *fx)
{
    Pedal_UI_DefaultEditScreen_Draw(&Screen);
}

void Pedal_DistorsionHandleInput(Pedal_Distorsion *fx)
{
    Pedal_UI_DefaultEditScreen_HandleInput(&Screen);
}

void Pedal_DistorsionProcessAudio(Pedal_Distorsion *fx)
{
    // Fx_AA(fx->aaFirs + 0);
    //
    // f32         gain     = fx->potGain.value / (f32) fx->potGain.degreeRange;
    // const float MAX_GAIN = 1000;
    //
    // const float k = 10;
    //
    // for (int i = 0; i < DSP_CHUNK_SIZE; ++i)
    // {
    //     f32 y = DSP_WorkBuf[i] * gain * MAX_GAIN;
    //     y     = clamp(y, -1.0F, 1.0F);
    //
    //     f32 a = expf(k * y);
    //     f32 b = 1 / a;
    //
    //     f32 h = (a - b) / (a + b);
    //
    //     DSP_WorkBuf[i] = 0 ? y : h;
    // }
    //
    // Fx_AA(fx->aaFirs + 1);
}

static constexpr int PEDAL_DISTORSION_SERIALIZATION_SIZE = 3 * sizeof(f32);

u32 Pedal_DistorsionSerialize(Pedal_Distorsion *fxIn, void *bufOut)
{
    if (fxIn)
    {
        bufOut += IO_Write_f32(fxIn->fxInstance.gain, bufOut);
        bufOut += IO_Write_f32(fxIn->fxInstance.dist, bufOut);
        bufOut += IO_Write_f32(fxIn->fxInstance.volume, bufOut);
    }

    return PEDAL_DISTORSION_SERIALIZATION_SIZE;
}

u32 Pedal_DistorsionDeserialize(Pedal_Distorsion *fxOut, void *bufIn)
{
    bufIn += IO_ReadToPtr_f32(&fxOut->fxInstance.gain, bufIn);
    bufIn += IO_ReadToPtr_f32(&fxOut->fxInstance.dist, bufIn);
    bufIn += IO_ReadToPtr_f32(&fxOut->fxInstance.volume, bufIn);

    return PEDAL_DISTORSION_SERIALIZATION_SIZE;
}
