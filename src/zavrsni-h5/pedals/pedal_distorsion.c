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
    Fx_Distorsion(&fx->fxInstance);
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
