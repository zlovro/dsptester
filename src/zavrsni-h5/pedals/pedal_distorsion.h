//
// Created by lovro on 19/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_DISTORSION_H
#define PEDAL_DISTORSION_H

#include "types.h"
#include "pedal.h"
#include "ui/ui_control.h"
#include <audiofx/fx_xpass.h>

#include "audiofx/fx_ds.h"

#define PEDAL_DISTORSION_AA_COUNT 2
#define PEDAL_DISTORSION_HIPASS_COUNT 2

typedef pstruct Pedal_Distorsion
{
    PEDAL_COMMON_DATA(Fx_DistorsionInstance);
    POTS_ARRAY(3, potGain, potDistorsion, potVolume);
} Pedal_Distorsion;

extern void Pedal_DistorsionInit(Pedal_Distorsion *fx);
extern void Pedal_DistorsionDraw(Pedal_Distorsion *fx);
extern void Pedal_DistorsionHandleInput(Pedal_Distorsion *fx);
extern void Pedal_DistorsionProcessAudio(Pedal_Distorsion *fx);

extern u32 Pedal_DistorsionSerialize(Pedal_Distorsion *fxIn, void *bufOut);
extern u32 Pedal_DistorsionDeserialize(Pedal_Distorsion *fxOut, void *bufIn);

#endif //PEDAL_DISTORSION_H
