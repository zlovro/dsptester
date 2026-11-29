//
// Created by lovro on 19/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_EQ_H
#define PEDAL_EQ_H

#include "types.h"
#include "pedal.h"

#include <audiofx/fx_eq.h>

typedef pstruct Pedal_Eq
{
    PEDAL_COMMON_DATA(Fx_EqInstance);

    u8 faderPos[PEDAL_FX_EQ_BAND_COUNT];
} Pedal_Eq;

#define PEDAL_EQ_MAX_DB 20
#define PEDAL_EQ_MIN_DB (-PEDAL_EQ_MAX_DB)

#define PEDAL_EQ_MAX_DB_LIN DB_20
#define PEDAL_EQ_MIN_DB_LIN DB_N20

#define PEDAL_EQ_DELTA_DB 12
#define PEDAL_EQ_DB_LINE_COUNT (1 + (PEDAL_EQ_MAX_DB - PEDAL_EQ_MIN_DB) / PEDAL_EQ_DELTA_DB)

#define PEDAL_EQ_GAIN_STEP DB_1

extern void Pedal_EqInit(Pedal_Eq *fx);
extern void Pedal_EqDraw(Pedal_Eq *fx);
extern void Pedal_EqHandleInput(Pedal_Eq *fx);
extern void Pedal_EqProcessAudio(Pedal_Eq *fx);

extern u32 Pedal_EqSerialize(Pedal_Eq *fxIn, void *bufOut);
extern u32 Pedal_EqDeserialize(Pedal_Eq *fxOut, void *bufIn);

extern void Pedal_EqBandUpdate(Pedal_Eq *fx, int band, u16 freq, f32 gain, f32 q);
extern void Pedal_EqBandUpdateByFreq(Pedal_Eq *fx, u16 searchFreq, f32 gain, f32 q);

#endif //PEDAL_EQ_H
