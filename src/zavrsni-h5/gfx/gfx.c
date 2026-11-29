//
// Created by lovro on 14/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "gfx.h"

#include <stdio.h>

#include <gfx/ui_common.h>
#include <gfx/st7920.h>

#include <screens/pedalboard.h>
#include <screens/textedit.h>
#include <screens/tuner.h>

u32 GFX_FrameCounter = 0;

void GFX_Init()
{
}

void GFX_PreDraw()
{
    ST7920_Seek(ST7920_ORIGIN_X, ST7920_ORIGIN_Y);

    ST7920_ClearBack();
    ST7920_DrawRectangleOutline(0, 0, ST7920_WIDTH, ST7920_HEIGHT, ST7920_ORIGIN_X);

    ST7920_DottedOffset = GFX_FrameCounter / 4;
}

void GFX_Draw()
{
    GFX_PreDraw();

    switch (UI_CurrentScreenId)
    {
        case UI_SCR_PEDALBOARD:
        {
            ST7920_DrawStringAtPos(Pedalboard_ActivePreset->name, UI_PRESET_TEXT_X_POS, UI_PRESET_TEXT_Y_POS);

            char presetIdxStr[4];
            sprintf(presetIdxStr, "%02d", (int) (1 + Pedalboard_ActivePreset - Pedalboard_Presets));

            ST7920_DrawStringAtPosRightJustified(presetIdxStr, ST7920_WIDTH - ST7920_ORIGIN_X - UI_GENERIC_MARGIN, UI_PRESET_TEXT_Y_POS);

            if (Pedalboard_PresetTextSelected)
            {
                ST7920_InvertRegion(UI_PRESET_TEXT_X_POS - 1, UI_PRESET_TEXT_Y_POS - 1, UI_PRESET_TEXT_X_POS + ST7920_GetStringWidth(Pedalboard_ActivePreset->name) + 1, UI_PRESET_TEXT_Y_POS - 1 + ST7920_LINE_HEIGHT);
            }

            Pedalboard_Draw();
            break;
        }

        case UI_SCR_PEDALBOARD_EDIT:
        {
            ST7920_DrawStringAtPos("Editing board", UI_PRESET_TEXT_X_POS, UI_PRESET_TEXT_Y_POS);

            // char presetIdxStr[4];
            // sprintf(presetIdxStr, "%02d", (int) (1 + Pedalboard_ActivePreset - Pedalboard_Presets));

            // ST7920_DrawStringAtPosRightJustified(presetIdxStr, ST7920_WIDTH - ST7920_ORIGIN_X - UI_GENERIC_MARGIN, UI_PRESET_TEXT_Y_POS);

            Pedalboard_Draw();
            break;
        }

        case UI_SCR_TUNER:
        {
            Tuner_Draw();
            break;
        }

        case UI_SCR_PEDAL_EDIT:
        {
            Effect_CommonData *pedal = Pedalboard_Pedals[Pedalboard_SelectedPedalIndex];
            Effect_Blueprint * bp    = Effect_Registry[pedal->id].blueprint;

            bp->funcDraw(pedal);
            break;
        }
        case UI_SCR_OPTIONS:
        {
            break;
        }
        case UI_SCR_TEXT_EDIT:
        {
            TextEdit_Draw();
            break;
        }

        default: break;
    }

    GFX_FrameCounter++;

    ST7920_BackToFront();
}
