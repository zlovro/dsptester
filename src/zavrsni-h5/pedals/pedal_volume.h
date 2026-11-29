//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_VOLUME_H
#define PEDAL_VOLUME_H

#include <types.h>
#include <pedals/pedal.h>
#include <audiofx/fx_volume.h>
#include <ui/ui_control.h>

typedef pstruct Pedal_Volume
{
    PEDAL_COMMON_DATA(Fx_VolumeInstance);

    POTS_ARRAY(1, potVolume);
} Pedal_Volume;

extern void Pedal_VolumeInit(Pedal_Volume *fx);
extern void Pedal_VolumeDraw(Pedal_Volume *fx);
extern void Pedal_VolumeHandleInput(Pedal_Volume *fx);
extern void Pedal_VolumeProcessAudio(Pedal_Volume *fx);

extern u32 Pedal_VolumeSerialize(Pedal_Volume *fxIn, void *bufOut);
extern u32 Pedal_VolumeDeserialize(Pedal_Volume *fxOut, void *bufIn);

#endif //PEDAL_VOLUME_H
