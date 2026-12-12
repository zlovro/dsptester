//
// Created by lovro on 12.12.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_COMPRESSOR_H
#define PEDAL_COMPRESSOR_H

#include "pedal.h"
#include "types.h"
#include "audiofx/fx_compressor.h"

#include <ui/ui_control.h>

typedef pstruct Pedal_Compressor
{
    PEDAL_COMMON_DATA(Fx_CompressorInstance);

    POTS_ARRAY(3, potThresholdDb, potRatio, potGainDb);
} Pedal_Compressor;

void Pedal_CompressorInit(Pedal_Compressor *fx);
void Pedal_CompressorDraw(Pedal_Compressor *fx);
void Pedal_CompressorHandleInput(Pedal_Compressor *fx);
void Pedal_CompressorProcessAudio(Pedal_Compressor *fx);

u32 Pedal_CompressorSerialize(Pedal_Compressor *fxIn, void *bufOut);
u32 Pedal_CompressorDeserialize(Pedal_Compressor *fxOut, void *bufIn);

#endif //PEDAL_COMPRESSOR_H
