//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "input.h"

#include <stdio.h>

#include "screens/pedalboard.h"
#include "screens/textedit.h"
#include "ui/ui_common.h"

#include <types.h>

#if IS_EMU
#include "emu.h"
#endif

InputData InputData_Data              = {};
u32       Input_ScreenChangeTimestamp = 0;

static InputData_Raw InputData_DataRawPrev = {};
static UI_ScreenId   Input_LastScreenId    = UI_SCR_PEDALBOARD;

// (curr, prev) --> Input_ButtonState
#define INPUT_MERGE_BTN_STATE(curr, prev) ((Input_ButtonState)((curr) << 1) | (prev))

Input_BtnDownTimestampData Input_BtnDownTimestamps = {};

void Input_Handle(InputData_Raw rawCurr)
{
    u32 tick;

    #if IS_EMU
    tick = EMU_GetTick();
    #else
    tick = HAL_GetTick();
    #endif

    InputData_Raw rawPrev = InputData_DataRawPrev;

    InputData_Data.btnHome      = INPUT_MERGE_BTN_STATE(rawCurr.btnHome, rawPrev.btnHome);
    InputData_Data.btnEditBoard = INPUT_MERGE_BTN_STATE(rawCurr.btnEditBoard, rawPrev.btnEditBoard);
    InputData_Data.btnSave      = INPUT_MERGE_BTN_STATE(rawCurr.btnSave, rawPrev.btnSave);
    InputData_Data.btnNext      = INPUT_MERGE_BTN_STATE(rawCurr.btnNext, rawPrev.btnNext);
    InputData_Data.btnPrev      = INPUT_MERGE_BTN_STATE(rawCurr.btnPrev, rawPrev.btnPrev);
    InputData_Data.rotaryBtn    = INPUT_MERGE_BTN_STATE(rawCurr.rotaryBtn, rawPrev.rotaryBtn);

    u16 algValue                 = clamp(rawCurr.algPedalValue, INPUT_ALG_PEDAL_DEADZONE, 4095 - INPUT_ALG_PEDAL_DEADZONE);
    InputData_Data.algPedalValue = (u16) (4095.0F * ((f32) (algValue - INPUT_ALG_PEDAL_DEADZONE) / (4095.0F - INPUT_ALG_PEDAL_DEADZONE - INPUT_ALG_PEDAL_DEADZONE)));

    #if IS_EMU == 0

    // not actually a button but has the same DOWN, UP etc. states
    Input_ButtonState rotaryAState = INPUT_MERGE_BTN_STATE(rawCurr.rotaryA, rawPrev.rotaryA);
    // Input_ButtonState rotaryBState = INPUT_MERGE_BTN_STATE(rawCurr.rotaryB, prev.rotaryB);

    Input_Direction rotaryDir = INPUT_DIR_NULL;

    if (!rawCurr.rotaryB)
    {
        // A is rising and B is 0
        if (rotaryAState == INPUT_BTN_DOWN)
        {
            rotaryDir = INPUT_DIR_L;
        }
        // A is falling and B is 0
        else if (rotaryAState == INPUT_BTN_UP)
            rotaryDir = INPUT_DIR_R; {
        }

        /*
         * XOR is equivalent to a conditional NOT.
         * if INPUT_ROTARY_FLIP is 1, the LSB of rotaryDir will be flipped.
         *
         * Since DIR_L = 0, DIR_R = 1, DIR_NULL = 2, flipping the LSB will change L to R
         * and vice versa without affecting the state of rotaryDir if rotaryDir == DIR_NULL
         */

        rotaryDir ^= INPUT_ROTARY_FLIP;
    }

    InputData_Data.rotaryDir = rotaryDir;
    #endif

    if (InputData_Data.rotaryBtn == INPUT_BTN_DOWN)
    {
        Input_BtnDownTimestamps.rotary = tick;
    }

    if (InputData_Data.btnNext == INPUT_BTN_DOWN)
    {
        Input_BtnDownTimestamps.next = tick;
    }

    if (InputData_Data.btnPrev == INPUT_BTN_DOWN)
    {
        Input_BtnDownTimestamps.prev = tick;
    }

    // handle analog pedal


    InputData_DataRawPrev = rawCurr;

    bool longEnoughInScreen = tick < 1000 || tick - Input_ScreenChangeTimestamp >= 1000;

    switch (UI_CurrentScreenId)
    {
        case UI_SCR_PEDALBOARD:
        {
            Pedalboard_HandleInput();
            break;
        }
        case UI_SCR_PEDALBOARD_EDIT:
        {
            Pedalboard_HandleInput();
            break;
        }
        case UI_SCR_TUNER:
        {
            break;
        }
        case UI_SCR_PEDAL_EDIT:
        {
            bool heldRotaryLongEnough = INPUT_IS_BTN_PRESSED(InputData_Data.rotaryBtn) && tick - Input_BtnDownTimestamps.rotary >= 1000;
            if (tick - Input_ScreenChangeTimestamp >= 1000 && heldRotaryLongEnough)
            {
                Pedalboard_IgnoreInputCounter = 1;
                UI_CurrentScreenId            = UI_SCR_PEDALBOARD;
                break;
            }

            // this will never be null, the active pedal must be non-NULL in order to go from UI_SCR_PEDALBOARD --> UI_SCR_PEDAL_EDIT
            Pedal_CommonData *pedal = Pedalboard_Pedals[Pedalboard_SelectedPedalIndex];
            Pedal_Blueprint * bp    = Pedal_Registry[pedal->id].blueprint;

            bp->funcHandleInput(pedal);
            break;
        }
        case UI_SCR_TEXT_EDIT:
        {
            TextEdit_HandleInput();
            break;
        }

        default: break;
    }

    bool canGoToHome       = InputData_Data.btnHome == INPUT_BTN_DOWN;
    bool canEditPedalboard = InputData_Data.btnEditBoard == INPUT_BTN_DOWN;

    bool canGoToTuner = longEnoughInScreen &&
                        ((INPUT_IS_BTN_PRESSED(InputData_Data.btnNext) && InputData_Data.btnPrev == INPUT_BTN_UP) ||
                         (INPUT_IS_BTN_PRESSED(InputData_Data.btnPrev) && InputData_Data.btnNext == INPUT_BTN_UP));
    if (canGoToHome)
    {
        if (UI_CurrentScreenId == UI_SCR_TEXT_EDIT)
        {
            TextEdit_Apply();
        }
        UI_CurrentScreenId = UI_SCR_PEDALBOARD;
    }
    else if (canEditPedalboard)
    {
        if (UI_CurrentScreenId == UI_SCR_PEDALBOARD_EDIT)
        {
            UI_CurrentScreenId = UI_SCR_PEDALBOARD;
        }
        else
        {
            UI_CurrentScreenId = UI_SCR_PEDALBOARD_EDIT;
        }
    }
    else if (canGoToTuner)
    {
        if (UI_CurrentScreenId == UI_SCR_TUNER)
        {
            Pedalboard_IgnoreInputCounter = 2;
            UI_CurrentScreenId            = UI_SCR_PEDALBOARD;
        }
        else
        {
            UI_CurrentScreenId = UI_SCR_TUNER;
        }
    }

    if (UI_CurrentScreenId != Input_LastScreenId)
    {
        // InputData_DataRawPrev = (InputData_Raw){};
        // rawCurr               = (InputData_Raw){};

        // InputData_Data = (InputData){
        //     .rotaryDir = INPUT_DIR_NULL
        // };
        Input_ScreenChangeTimestamp = tick;
    }
    Input_LastScreenId = UI_CurrentScreenId;
}
