//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedal_volume.h"

#include "iohelper.h"
#include <ui/ui_common_pedal.h>

static Pedal_UI_DefaultEditScreen Screen;

void Pedal_VolumeInit(Pedal_Volume *fx)
{
    Fx_VolumeInstance_Init(&fx->fxInstance, 1.0F);

    Pedal_UI_DefaultEditScreen_Init(&Screen, fx->pots, ARRAY_CNT(fx->pots), "VOL");
}

void Pedal_VolumeDraw(Pedal_Volume *fx)
{
    Pedal_UI_DefaultEditScreen_Draw(&Screen);
}

void Pedal_VolumeHandleInput(Pedal_Volume *fx)
{
    Pedal_UI_DefaultEditScreen_HandleInput(&Screen);
}

void Pedal_VolumeProcessAudio(Pedal_Volume *fx)
{
    Fx_Volume(&fx->fxInstance);
}

static constexpr int PEDAL_VOLUME_SERIALIZATION_SIZE = sizeof(f32);

u32 Pedal_VolumeSerialize(Pedal_Volume *fxIn, void *bufOut)
{
    if (fxIn)
    {
        bufOut += IO_Write_f32(fxIn->fxInstance.volume, bufOut);
    }

    return PEDAL_VOLUME_SERIALIZATION_SIZE;
}

u32 Pedal_VolumeDeserialize(Pedal_Volume *fxOut, void *bufIn)
{
    bufIn += IO_ReadToPtr_f32(&fxOut->fxInstance.volume, bufIn);

    return PEDAL_VOLUME_SERIALIZATION_SIZE;
}
