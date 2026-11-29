//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_VOLUME_H
#define FX_VOLUME_H

#include <types.h>

typedef struct Fx_VolumeInstance
{
    f32 volume;
} Fx_VolumeInstance;

extern void Fx_VolumeInstance_Init(Fx_VolumeInstance *instance, f32 volume);
extern void Fx_Volume(Fx_VolumeInstance *instance);

#endif //FX_VOLUME_H
