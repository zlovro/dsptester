//
// Created by lovro on 12.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedal_compressor.h"

#include "iohelper.h"

#include <ui/ui_common_pedal.h>

static Pedal_UI_DefaultEditScreen Screen;

void Pedal_CompressorInit(Pedal_Compressor *fx)
{
    Fx_CompressorInstance_Init(&fx->fxInstance, DB_N6, 4, DB_2);

    Pedal_UI_DefaultEditScreen_Init(&Screen, fx->pots, ARRAY_CNT(fx->pots), "THR", "RAT", "GAIN");
}

void Pedal_CompressorDraw(Pedal_Compressor *fx)
{
    Pedal_UI_DefaultEditScreen_Draw(&Screen);
}

void Pedal_CompressorHandleInput(Pedal_Compressor *fx)
{
    Pedal_UI_DefaultEditScreen_HandleInput(&Screen);
}


void Pedal_CompressorProcessAudio(Pedal_Compressor *fx)
{
    Fx_Compressor(&fx->fxInstance);
}

static constexpr int PEDAL_COMPRESSOR_SERIALIZATION_SIZE = sizeof(f32) * 3;

u32 Pedal_CompressorSerialize(Pedal_Compressor *fxIn, void *bufOut)
{
    if (fxIn)
    {
        bufOut += IO_Write_f32(fxIn->fxInstance.thresholdDb, bufOut);
        bufOut += IO_Write_f32(fxIn->fxInstance.ratio, bufOut);
        bufOut += IO_Write_f32(fxIn->fxInstance.gainDb, bufOut);
    }

    return PEDAL_COMPRESSOR_SERIALIZATION_SIZE;
}

u32 Pedal_CompressorDeserialize(Pedal_Compressor *fxOut, void *bufIn)
{
    f32 thr, ratio, gain;

    bufIn += IO_ReadToPtr_f32(&thr, bufIn);
    bufIn += IO_ReadToPtr_f32(&ratio, bufIn);
    bufIn += IO_ReadToPtr_f32(&gain, bufIn);

    Fx_CompressorSetThresholdDb(&fxOut->fxInstance, thr);
    Fx_CompressorSetGainDb(&fxOut->fxInstance, gain);

    return PEDAL_COMPRESSOR_SERIALIZATION_SIZE;
}
