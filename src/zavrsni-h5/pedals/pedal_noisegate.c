//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedal_noisegate.h"

#include "iohelper.h"

#include <ui/ui_common_pedal.h>

static Pedal_UI_DefaultEditScreen Screen;

void Pedal_NoiseGateInit(Pedal_NoiseGate *fx)
{
    Fx_NoiseGateInstance_Init(&fx->fxInstance, DB_N60, 2, 2, 20);

    Pedal_UI_DefaultEditScreen_Init(&Screen, fx->pots, ARRAY_CNT(fx->pots), "THR");
}

void Pedal_NoiseGateDraw(Pedal_NoiseGate *fx)
{
    Pedal_UI_DefaultEditScreen_Draw(&Screen);
}

void Pedal_NoiseGateHandleInput(Pedal_NoiseGate *fx)
{
    Pedal_UI_DefaultEditScreen_HandleInput(&Screen);
}


void Pedal_NoiseGateProcessAudio(Pedal_NoiseGate *fx)
{
    Fx_NoiseGate(&fx->fxInstance);
}

static constexpr int PEDAL_NOISEGATE_SERIALIZATION_SIZE = sizeof(f32);

u32 Pedal_NoiseGateSerialize(Pedal_NoiseGate *fxIn, void *bufOut)
{
    if (fxIn)
    {
        bufOut += IO_Write_f32(fxIn->fxInstance.thresholdSq, bufOut);
    }

    return PEDAL_NOISEGATE_SERIALIZATION_SIZE;
}

u32 Pedal_NoiseGateDeserialize(Pedal_NoiseGate *fxOut, void *bufIn)
{
    bufIn += IO_ReadToPtr_f32(&fxOut->fxInstance.thresholdSq, bufIn);

    return PEDAL_NOISEGATE_SERIALIZATION_SIZE;
}
