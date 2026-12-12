//
// Created by lovro on 19/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDALS_H
#define PEDALS_H

#include <types.h>

// ALWAYS sort in alphabetical order!!
enum PedalId : u16
{
    PEDAL_ID_COMPRESSOR, // CMP
    PEDAL_ID_DISTORSION, // DS
    PEDAL_ID_EQ,         // EQ
    PEDAL_ID_NOISEGATE,  // GAT
    PEDAL_ID_VOLUME,     // VOL
    PEDAL_COUNT,

    PEDAL_ID_INVALID = 0xFFFF
};

typedef enum PedalId PedalId;

// all 4 functions: func(void* fxInstance)
typedef void (*FuncPedalInit)(void *);
typedef void (*FuncPedalDraw)(void *);
typedef void (*FuncPedalHandleInput)(void *);
typedef void (*FuncPedalProcessAudio)(void *);

// 2 functions: u32 func(void* fxInstance, void* buf) - returns size, if fxInstance is NULL return the size of bytes to write
typedef u32 (*FuncPedalSerialize)(void *, void *);
typedef u32 (*FuncPedalDeserialize)(void *, void *);

typedef struct Pedal_CommonData
{
    PedalId id;
    u8      selectedIdx;
} Pedal_CommonData;

typedef struct Pedal_Blueprint
{
    // corresponding instance size in bytes
    u32 instanceSize;

    FuncPedalInit         funcInit;
    FuncPedalDraw         funcDraw;
    FuncPedalProcessAudio funcProcessAudio;
    FuncPedalHandleInput  funcHandleInput;

    FuncPedalSerialize   funcSerialize;
    FuncPedalDeserialize funcDeserialize;

    char abbrev[4];

    PedalId id;

    // max num. of instances
    u8 maxInstances;
} Pedal_Blueprint;

#define PEDAL_COMMON_DATA(fxType) Pedal_CommonData common; fxType fxInstance
#define PEDAL_BLUEPRINT(_type, _id, _abbrev, _maxNum) \
    (Pedal_Blueprint){ \
        .instanceSize = sizeof(_type), \
        .id = _id, \
        .abbrev = _abbrev, \
        .funcDraw = (FuncPedalDraw) (_type ## Draw), \
        .funcHandleInput =(FuncPedalHandleInput) (_type ## HandleInput), \
        .funcInit = (FuncPedalInit) (_type ## Init), \
        .funcProcessAudio = (FuncPedalProcessAudio) (_type ## ProcessAudio), \
        .funcSerialize = (FuncPedalSerialize) (_type ## Serialize), \
        .funcDeserialize = (FuncPedalDeserialize) (_type ## Deserialize), \
        .maxInstances = _maxNum \
    }
#define PEDAL_POT_COUNT(fx) (sizeof(fx->pots) / sizeof(Potentiometer))

#define PEDAL_GET(t, id, idx) (((struct t*)((Pedal_Registry + id)->instances)) + idx)
#define PEDAL_GET0(t, id) PEDAL_GET(t, id, 0)

void Pedal_RegisterPedals();

typedef struct PedalRegistryEntry
{
    Pedal_Blueprint *blueprint;
    void *           instances;
} Pedal_RegistryEntry;

extern bool Pedal_RegistryDone;

extern Pedal_RegistryEntry Pedal_Registry[];
extern f32                 Pedal_LastSample;

#endif //PEDALS_H
