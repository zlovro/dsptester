//
// Created by lovro on 15.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedal_wah.h"

#include "iohelper.h"
#include "ui/ui_common_pedal.h"

static Pedal_UI_DefaultEditScreen Screen;

void Pedal_WahInit(Pedal_Wah *fx)
{
    Fx_WahInstance_Init(&fx->fxInstance);

    Pedal_UI_DefaultEditScreen_Init(&Screen, fx->pots, ARRAY_CNT(fx->pots), "WAH");
}

void Pedal_WahDraw(Pedal_Wah *fx)
{
    Pedal_UI_DefaultEditScreen_Draw(&Screen);
}

void Pedal_WahHandleInput(Pedal_Wah *fx)
{
    Pedal_UI_DefaultEditScreen_HandleInput(&Screen);
}

void Pedal_WahProcessAudio(Pedal_Wah *fx)
{
    Fx_Wah(&fx->fxInstance);
}

static constexpr int PEDAL_WAH_SERIALIZATION_SIZE = sizeof(f32);

u32 Pedal_WahSerialize(Pedal_Wah *fxIn, void *bufOut)
{
    if (fxIn)
    {
        bufOut += IO_Write_f32(fxIn->fxInstance.wah, bufOut);
    }

    return PEDAL_WAH_SERIALIZATION_SIZE;
}

u32 Pedal_WahDeserialize(Pedal_Wah *fxOut, void *bufIn)
{
    bufIn += IO_ReadToPtr_f32(&fxOut->fxInstance.wah, bufIn);

    return PEDAL_WAH_SERIALIZATION_SIZE;
}
