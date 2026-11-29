//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_NOISEGATE_H
#define PEDAL_NOISEGATE_H

#include "pedal.h"
#include "types.h"
#include "audiofx/fx_noisegate.h"

#include <ui/ui_control.h>

typedef pstruct Pedal_NoiseGate
{
    PEDAL_COMMON_DATA(Fx_NoiseGateInstance);

    POTS_ARRAY(1, potThreshold);
} Pedal_NoiseGate;

extern void Pedal_NoiseGateInit(Pedal_NoiseGate *fx);
extern void Pedal_NoiseGateDraw(Pedal_NoiseGate *fx);
extern void Pedal_NoiseGateHandleInput(Pedal_NoiseGate *fx);
extern void Pedal_NoiseGateProcessAudio(Pedal_NoiseGate *fx);

extern u32 Pedal_NoiseGateSerialize(Pedal_NoiseGate *fxIn, void *bufOut);
extern u32 Pedal_NoiseGateDeserialize(Pedal_NoiseGate *fxOut, void *bufIn);

#endif //PEDAL_NOISEGATE_H
