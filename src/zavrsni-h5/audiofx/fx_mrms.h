//
// Created by lovro on 22.11.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef FX_MRMS_H
#define FX_MRMS_H

#include <types.h>

/*
 * SOURCES:
 * - (22. 11. 2026.) https://github.com/pms67/IFX-Guitar-DSP/blob/main/firmware/InfiniFX-Reloaded-TikiDrive_Firmware/Core/Inc/IFX_MovingRMS.h
 */

#define PEDAL_FX_MRMS_MAX_BUF 2500

typedef struct Fx_MovingRMSInstance
{
    uint16_t sampleCount;
    uint16_t counter;

    f32 invSampleCount;

    f32 in[PEDAL_FX_MRMS_MAX_BUF];
    f32 outSq;
} Fx_MovingRMSInstance;

extern void Fx_MovingRMSInstance_Init(Fx_MovingRMSInstance *instance, u16 sampleCount);
extern f32 Fx_MovingRMSSingleshot(Fx_MovingRMSInstance *instance, f32 sample);

#endif //FX_MRMS_H
