//
// Created by lovro on 13/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_DS_H
#define FX_DS_H

#include <types.h>

typedef struct Fx_DistorsionInstance
{
    f32 gain;
    f32 dist; // dry/wet
    f32 volume;
} Fx_DistorsionInstance;

extern void Fx_DistorsionInstance_Init(Fx_DistorsionInstance *instance, f32 gain, f32 dist, f32 volume);
extern void Fx_Distorsion(Fx_DistorsionInstance *instance);

#endif //FX_DS_H
