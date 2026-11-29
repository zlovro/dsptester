//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDALBOARD_H
#define PEDALBOARD_H

#include <pedals/pedal.h>
#include <assert.h>
#include <ui/ui_control.h>

#define PEDALBOARD_PEDAL_COUNT 6

#define PEDALBOARD_ROWS 2
#define PEDALBOARD_COLS 3

static_assert(PEDALBOARD_ROWS * PEDALBOARD_COLS == PEDALBOARD_PEDAL_COUNT);

#define PEDALBOARD_MARGIN 2

#define PEDALBOARD_PEDAL_PADDING 2
#define PEDALBOARD_PEDAL_WIDTH (3 * (ST7920_MAX_GLYPH_WIDTH + ST7920_FONT_SPACING_X) + 2 * (3 + 1)) // 2 * (3 + 1) width for arrow characters
#define PEDALBOARD_PEDAL_HEIGHT (ST7920_FONT_HEIGHT + 2 * PEDALBOARD_PEDAL_PADDING + 4)

#define PEDALBOARD_PRESET_MAX_NAME_LENGTH 11
#define PEDALBOARD_PRESET_COUNT 99

#define PEDALBOARD_PEDAL_MAX_MODIFIED (UICONTORL_PEDAL_MAX_CONTROLS * PEDALBOARD_PEDAL_COUNT)

typedef union Pedalboard_Value
{
    u32 u32;
    u16 u16;
    u8  u8;

    bool b;

    s32 s32;
    s16 s16;
    s8  s8;

    f32 flt;
} Pedalboard_Value;

static_assert(sizeof(Pedalboard_Value) == 4);

typedef struct Pedalboard_Preset
{
    Pedalboard_Value modifiedValues[PEDALBOARD_PEDAL_MAX_MODIFIED];

    char name[PEDALBOARD_PRESET_MAX_NAME_LENGTH + 1];

    // if LSB set: 1st pedal is on, 1 left of LSB is set: 2nd pedal is on etc.
    u8 activePedals;

    // if LSB set: 1st pedal is modded, 1 left of LSB is set: 2nd pedal is modded etc.
    // used for rendering.
    u8 modifiedPedals;

    // index of pedal which has foot pedal mapped to it, 0xFF if none
    // only used for rendering.
    u8 footMapPedalIdx;
} Pedalboard_Preset;

extern Pedalboard_Preset  Pedalboard_Presets[];
extern Pedalboard_Preset *Pedalboard_ActivePreset;
extern int                Pedalboard_IgnoreInputCounter;

extern Pedal_CommonData *Pedalboard_Pedals[];
#define PEDALBOARD_GET(t, idx) ((t*)(Pedalboard_Pedals[idx]))

// pedal thats being hovered over
extern int  Pedalboard_SelectedPedalIndex;
extern bool Pedalboard_PresetTextSelected;

// must be ran after
extern void Pedalboard_Init();
extern void Pedalboard_Draw();

extern void Pedalboard_InsertExisting(int pos, Pedal_CommonData *pedal);
extern void Pedalboard_InsertNew(int pos, PedalId pedalId);

#define Pedalboard_ClearSlot(pos) Pedalboard_Pedals[pos] = NULL
#define Pedalboard_ClearAll() for (int _i = 0; _i < PEDALBOARD_PEDAL_COUNT; ++_i) {Pedalboard_ClearSlot(_i);}

extern void Pedalboard_SelectNextControl();
extern void Pedalboard_SelectPrevControl();

extern void Pedalboard_HandleInput();

extern void Pedalboard_StateSerialize(void **outBufPtr);
extern void Pedalboard_StateDeserialize(void *inBuf);

extern void Pedalboard_SelectNextPreset();
extern void Pedalboard_SelectPrevPreset();
extern void Pedalboard_RefreshPreset();

#endif //PEDALBOARD_H
