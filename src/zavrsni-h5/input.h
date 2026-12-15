//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef INPUT_H
#define INPUT_H

#include <types.h>

typedef enum Input_Direction
{
    INPUT_DIR_L,
    INPUT_DIR_R,
    INPUT_DIR_NULL,
} Input_Direction;

/**
 * bits: CP (current | previous)
 * (curr << 1) | prev
 *
 * C | P | Y
 * 0 | 0 | NULL
 * 0 | 1 | UP
 * 1 | 0 | DOWN
 * 1 | 1 | HELD
 */
typedef enum Input_ButtonState
{
    INPUT_BTN_NULL = 0b00,
    INPUT_BTN_UP   = 0b01,
    INPUT_BTN_DOWN = 0b10,
    INPUT_BTN_HELD = 0b11,
} Input_ButtonState;

#define INPUT_IS_BTN_PRESSED(i) (i >= INPUT_BTN_DOWN)

#define INPUT_BTN_COUNT 3
#define INPUT_ALG_PEDAL_DEADZONE 200
#define INPUT_ROTARY_FLIP 1

typedef struct InputData
{
    u16 algPedalValue;

    Input_Direction   rotaryDir: 2;
    Input_ButtonState rotaryBtn: 2;

    Input_ButtonState btnHome     : 2;
    Input_ButtonState btnEditBoard: 2;
    Input_ButtonState btnSave     : 2;
    Input_ButtonState btnNext     : 2;
    Input_ButtonState btnPrev     : 2;
} InputData;

typedef struct InputData_Raw
{
    u16 algPedalValue;

    bool btnHome     : 1;
    bool btnEditBoard: 1;
    bool btnSave     : 1;
    bool btnNext     : 1;
    bool btnPrev     : 1;

    bool rotaryA  : 1;
    bool rotaryB  : 1;
    bool rotaryBtn: 1;
} InputData_Raw;

typedef struct Input_BtnDownTimestampData
{
    u32 rotary, next, prev, editBoard;
} Input_BtnDownTimestampData;

extern Input_BtnDownTimestampData Input_BtnDownTimestamps;

extern InputData InputData_Data;
extern u32       Input_ScreenChangeTimestamp;

// converts values from InputData_DataRaw to InputData_Data
void Input_Handle(InputData_Raw rawCurr);

#endif //INPUT_H
