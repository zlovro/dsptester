//
// Created by lovro on 15.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_WAH_H
#define PEDAL_WAH_H

#include <types.h>
#include <pedals/pedal.h>
#include <audiofx/fx_wah.h>
#include <ui/ui_control.h>

typedef pstruct Pedal_Wah
{
    PEDAL_COMMON_DATA(Fx_WahInstance);

    POTS_ARRAY(1, potWah);
} Pedal_Wah;

void Pedal_WahInit(Pedal_Wah *fx);
void Pedal_WahDraw(Pedal_Wah *fx);
void Pedal_WahHandleInput(Pedal_Wah *fx);
void Pedal_WahProcessAudio(Pedal_Wah *fx);

u32 Pedal_WahSerialize(Pedal_Wah *fxIn, void *bufOut);
u32 Pedal_WahDeserialize(Pedal_Wah *fxOut, void *bufIn);

#endif //PEDAL_WAH_H
