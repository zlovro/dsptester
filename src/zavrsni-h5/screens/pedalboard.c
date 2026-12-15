//
// Created by lovro on 12/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedalboard.h"

#include <assert.h>
#include <malloc.h>
#include <stdio.h>

#include <input.h>
#include <iohelper.h>
#include <screens/textedit.h>
#include <gfx/st7920.h>
#include <pedals/pedal_distorsion.h>
#include <pedals/pedal_noisegate.h>
#include <ui/ui_common.h>

#include "audiofx/fx_eq.h"
#include "gfx/gfx.h"
#include "pedals/pedal_eq.h"
#include "pedals/pedal_wah.h"

#if IS_EMU
#include <emu.h>
#endif

Pedalboard_Preset Pedalboard_Presets[PEDALBOARD_PRESET_COUNT] = {};
Pedal_CommonData *Pedalboard_Pedals[PEDALBOARD_PEDAL_COUNT]   = {};

Pedalboard_Preset *Pedalboard_ActivePreset = Pedalboard_Presets + 4;

int  Pedalboard_IgnoreInputCounter = 0;
int  Pedalboard_SelectedPedalIndex = 2;
bool Pedalboard_PresetTextSelected = false;

// choosing pedal in edit mode
static bool    Pedalboard_ChoosingPedal = false;
static PedalId Pedalboard_ChoosingTmpId = PEDAL_ID_INVALID;

void Pedalboard_Init()
{
    if (!Pedal_RegistryDone)
    {
        // Pedalboard must be initialized after all pedals are registered
        assert(false);
    }

    // pedalboard defaults

    Pedalboard_InsertNew(0, PEDAL_ID_NOISEGATE);
    Pedalboard_InsertNew(1, PEDAL_ID_WAH);
    Pedalboard_InsertNew(2, PEDAL_ID_DISTORSION);
    // Pedalboard_InsertNew(3, PEDAL_ID_CHORUS);
    Pedalboard_InsertNew(4, PEDAL_ID_EQ);
    Pedalboard_InsertNew(5, PEDAL_ID_VOLUME);

    Fx_WahBandSetWah(&PEDALBOARD_GET(Pedal_Wah, 1)->fxInstance, 0.5F);
    Fx_EqBandUpdate(&PEDALBOARD_GET(Pedal_Eq, 4)->fxInstance.bands[1], 2000, DB_N20, 2.0F);


    for (int i = 0; i < PEDALBOARD_PRESET_COUNT; ++i)
    {
        Pedalboard_Preset preset = {
            // all except wah
            .activePedals = 0b111'101,

            // VOL by default,
            .footMapPedalIdx = 5,

            .modifiedPedals = 0b101100,
        };

        sprintf(preset.name, "Preset %02d", i + 1);

        Pedalboard_Presets[i] = preset;
    }
}

void Pedalboard_Draw()
{
    bool editingBoard = UI_CurrentScreenId == UI_SCR_PEDALBOARD_EDIT;
    if (!editingBoard && Pedalboard_PresetTextSelected)
    {
        char presetNameRender[PEDALBOARD_PRESET_MAX_NAME_LENGTH + 1] = {};
        strcpy(presetNameRender, Pedalboard_ActivePreset->name);

        for (int i = PEDALBOARD_PRESET_MAX_NAME_LENGTH; i >= 0; --i)
        {
            char c = presetNameRender[i];
            if (c && c != ' ')
            {
                presetNameRender[i + 1] = 0;
                break;
            }
        }

        ST7920_InvertRegion(UI_PRESET_TEXT_X_POS - 1, UI_PRESET_TEXT_Y_POS - 1, UI_PRESET_TEXT_X_POS + ST7920_GetStringWidth(presetNameRender) + 1, UI_PRESET_TEXT_Y_POS - 1 + ST7920_LINE_HEIGHT);
    }

    constexpr int availableSpaceX = ST7920_WIDTH - 2 * UI_MARGIN_XY - 2 * PEDALBOARD_MARGIN;
    constexpr int avaiableSpaceY  = ST7920_HEIGHT - UI_MARGIN_HEADER_Y - UI_MARGIN_XY - PEDALBOARD_MARGIN * 2;

    constexpr int startX = UI_MARGIN_XY + PEDALBOARD_MARGIN;
    constexpr int startY = UI_MARGIN_HEADER_Y + PEDALBOARD_MARGIN;

    // ST7920_DrawRectangleOutline(startX, startY, availableSpaceX, avaiableSpaceY, 1);

    constexpr int totalPedalEmptySpaceX = availableSpaceX - PEDALBOARD_COLS * PEDALBOARD_PEDAL_WIDTH;
    static_assert(totalPedalEmptySpaceX > 0);

    constexpr int indivPedalSpacingX = totalPedalEmptySpaceX / (PEDALBOARD_COLS - 1);
    // static_assert(totalPedalEmptySpaceX % (PEDALBOARD_COLS - 1) == 0);
    static_assert(indivPedalSpacingX >= 2);

    constexpr int totalPedalEmptySpaceY = avaiableSpaceY - PEDALBOARD_ROWS * PEDALBOARD_PEDAL_HEIGHT;
    static_assert(totalPedalEmptySpaceY > 0);

    constexpr int indivPedalSpacingY = totalPedalEmptySpaceY / (PEDALBOARD_ROWS - 1);
    static_assert(totalPedalEmptySpaceY % (PEDALBOARD_ROWS - 1) == 0);
    static_assert(indivPedalSpacingY >= 3);

    int selectedPedalIdx = Pedalboard_SelectedPedalIndex;

    ST7920_DrawRectangleOutline(0, 0, ST7920_WIDTH, UI_MARGIN_HEADER_Y, UI_GENERIC_MARGIN);

    char tmp[16];

    bool    isEditing     = UI_CurrentScreenId == UI_SCR_PEDALBOARD_EDIT;
    bool    choosingPedal = Pedalboard_ChoosingPedal;
    PedalId choosingTmpId = Pedalboard_ChoosingTmpId;

    u8 activePedals = Pedalboard_ActivePreset->activePedals;
    u8 moddedPedals = Pedalboard_ActivePreset->modifiedPedals;
    u8 footIdx      = Pedalboard_ActivePreset->footMapPedalIdx;

    u16 algValue = InputData_Data.algPedalValue;

    for (int row = 0, i = 0, y = startY; row < PEDALBOARD_ROWS; ++row, y += PEDALBOARD_PEDAL_HEIGHT + indivPedalSpacingY)
    {
        for (int col = 0, x = startX; col < PEDALBOARD_COLS; ++col, x += PEDALBOARD_PEDAL_WIDTH + indivPedalSpacingX)
        {
            Pedal_CommonData *pedal = Pedalboard_Pedals[i];

            bool isMappedToFoot = i == footIdx;
            bool selected       = i == selectedPedalIdx;
            bool isActive       = activePedals >> i & 1;

            char *abbrev;

            // load pedal abbrev
            if (pedal)
            {
                Pedal_Blueprint *pedalBlueprint = Pedal_Registry[pedal->id].blueprint;

                abbrev = pedalBlueprint->abbrev;
            }
            else
            {
                abbrev = "--";
            }

            char *txtToDraw = abbrev;

            // add foot icon if mapped
            if (isMappedToFoot)
            {
                sprintf(tmp, "%s ", abbrev);
                txtToDraw = tmp;

                constexpr int algWidth  = 4;
                constexpr int algHeight = 7;

                int algX = x + PEDALBOARD_PEDAL_WIDTH - (10 - algWidth);
                int algY = y + 4;

                ST7920_DrawRectangleOutline1(algX, algY, algWidth, algHeight);

                int algPedalAmountY = (int) (((f32) algValue / 4095.0F) * (algHeight - 2));

                int algFillY = algY + 1 + (algHeight - 2 - algPedalAmountY);

                for (int b = 0; b < algWidth - 2; ++b)
                {
                    ST7920_DrawLineVertical(algX + 1 + b, algFillY, algPedalAmountY);
                }
            }

            // add arrows if editing board
            if (choosingPedal && selected && isEditing)
            {
                if (choosingTmpId >= PEDAL_COUNT)
                {
                    abbrev = "--";
                }
                else
                {
                    abbrev = Pedal_Registry[choosingTmpId].blueprint->abbrev;
                }

                sprintf(tmp, "%c%s%c", ST7920_FONT_ICON_ARROW_LEFT, abbrev, ST7920_FONT_ICON_ARROW_RIGHT);
                txtToDraw = tmp;
            }

            // draw pedal label
            ST7920_DrawStringCenteredInRect(txtToDraw, x, y, PEDALBOARD_PEDAL_WIDTH, PEDALBOARD_PEDAL_HEIGHT, true, true);

            // make pedal white if activated
            if (pedal && isActive)
            {
                ST7920_InvertRegion(x + 1, y + 1, x + PEDALBOARD_PEDAL_WIDTH - 1, y + PEDALBOARD_PEDAL_HEIGHT - 1);
            }

            // draw fat outline if selected
            if (selected)
            {
                ST7920_DrawRectangleOutlineNoCorners1(x - 1, y - 1, PEDALBOARD_PEDAL_WIDTH + 2, PEDALBOARD_PEDAL_HEIGHT + 2);
            }

            // draw connectors
            if (col < PEDALBOARD_COLS - 1)
            {
                ST7920_DrawLineHorizontal(x + PEDALBOARD_PEDAL_WIDTH + 1, y + PEDALBOARD_PEDAL_HEIGHT / 2, indivPedalSpacingX - 2);
            }

            // draw connectors
            if (col == PEDALBOARD_COLS - 1 && row < PEDALBOARD_ROWS - 1)
            {
                const int conn_startX = startX + PEDALBOARD_PEDAL_WIDTH / 2;
                const int conn_startY = y + PEDALBOARD_PEDAL_HEIGHT + 1;
                const int conn_endY   = conn_startY + 2;

                const int conn_endX = x + PEDALBOARD_PEDAL_WIDTH / 2;

                // ST7290_SetPixel(conn_endX, conn_startY - 1, 0);

                int k = conn_startY;
                for (; k <= conn_endY; k++)
                {
                    ST7290_SetPixel(conn_endX, k, 1);
                }

                ST7920_DrawLineHorizontal(conn_startX + 1, k, conn_endX - conn_startX - 1);

                for (k = k + 1; k != conn_startY + indivPedalSpacingY - 2; k++)
                {
                    ST7290_SetPixel(conn_startX, k, 1);
                }

                ST7920_DrawLineBresenham(conn_startX, k - 1, conn_startX - 2, k - 3);
                ST7920_DrawLineBresenham(conn_startX, k - 1, conn_startX + 2, k - 3);
            }

            ST7920_DrawRectangleOutlineEx(x, y, PEDALBOARD_PEDAL_WIDTH, PEDALBOARD_PEDAL_HEIGHT, 1, true, false);

            i++;
        }
    }
}

void Pedalboard_InsertExisting(int pos, Pedal_CommonData *pedal)
{
    Pedalboard_Pedals[pos] = pedal;
}

void Pedalboard_InsertNew(int pos, PedalId pedalId)
{
    if (pedalId >= PEDAL_COUNT)
    {
        // deactivate pedal if its about to be empty
        Pedalboard_ActivePreset->activePedals &= ~(1 << pos);

        Pedalboard_ClearSlot(pos);
        return;
    }

    Pedal_RegistryEntry *entry = Pedal_Registry + pedalId;

    Pedal_Blueprint *bp          = entry->blueprint;
    void *           instances   = entry->instances;
    u32              fxSizeBytes = bp->instanceSize;


    int foundInstances = 0;
    u32 matrix         = 0;

    for (int i = 0; i < PEDALBOARD_PEDAL_COUNT; ++i)
    {
        Pedal_CommonData *pedal = Pedalboard_Pedals[i];
        if (!pedal)
        {
            continue;
        }

        PedalId id = pedal->id;

        if (pedalId == id)
        {
            foundInstances++;

            int distance         = (void *) pedal - instances;
            int idxIntoInstances = distance / fxSizeBytes;

            matrix |= 1 << idxIntoInstances;
        }
    }

    if (foundInstances >= bp->maxInstances)
    {
        return;
    }

    // gets the index of the rightmost set bit + 1 (LSB = 1)
    u32 firstFreeIdx = __builtin_ffs(~matrix) - 1;

    if (firstFreeIdx >= PEDALBOARD_PEDAL_COUNT)
    {
        assert(false);
    }

    Pedal_CommonData *pedal = instances + firstFreeIdx * fxSizeBytes;
    bp->funcInit(pedal);

    Pedalboard_InsertExisting(pos, pedal);
}

void Pedalboard_SelectNextControl()
{
    Pedalboard_SelectedPedalIndex++;
    if (UI_CurrentScreenId == UI_SCR_PEDALBOARD_EDIT && Pedalboard_SelectedPedalIndex >= PEDALBOARD_PEDAL_COUNT)
    {
        Pedalboard_SelectedPedalIndex = 0;
        return;
    }

    if (Pedalboard_PresetTextSelected)
    {
        Pedalboard_SelectedPedalIndex = 0;
        Pedalboard_PresetTextSelected = false;
    }
    else if (Pedalboard_SelectedPedalIndex >= PEDALBOARD_PEDAL_COUNT)
    {
        Pedalboard_PresetTextSelected = true;
    }
}

void Pedalboard_SelectPrevControl()
{
    Pedalboard_SelectedPedalIndex--;
    if (UI_CurrentScreenId == UI_SCR_PEDALBOARD_EDIT && Pedalboard_SelectedPedalIndex < 0)
    {
        Pedalboard_SelectedPedalIndex = PEDALBOARD_PEDAL_COUNT - 1;
        return;
    }

    if (Pedalboard_PresetTextSelected)
    {
        Pedalboard_SelectedPedalIndex = PEDALBOARD_PEDAL_COUNT - 1;
        Pedalboard_PresetTextSelected = false;
    }
    else if (Pedalboard_SelectedPedalIndex < 0)
    {
        Pedalboard_PresetTextSelected = true;
    }
}

// static u32

void Pedalboard_HandleInput()
{
    u32 tick;

    #if IS_EMU
    tick = EMU_GetTick();
    #else
    tick = HAL_GetTick;
    #endif

    bool longEnoughInScreen = tick - Input_ScreenChangeTimestamp >= 1000;
    bool editingBoard       = UI_CurrentScreenId == UI_SCR_PEDALBOARD_EDIT;

    InputData in = InputData_Data;

    // rotary encoder input
    if (in.rotaryDir == INPUT_DIR_L)
    {
        if (Pedalboard_ChoosingPedal && editingBoard)
        {
            int id = Pedalboard_ChoosingTmpId;
            id--;

            if (id == -1)
            {
                id = PEDAL_ID_INVALID;
            }
            else if (id == PEDAL_ID_INVALID - 1)
            {
                id = PEDAL_COUNT - 1;
            }

            Pedalboard_ChoosingTmpId = id;
        }
        else
        {
            Pedalboard_SelectPrevControl();
        }
    }
    else if (in.rotaryDir == INPUT_DIR_R)
    {
        if (Pedalboard_ChoosingPedal && editingBoard)
        {
            int id = Pedalboard_ChoosingTmpId;
            id++;

            if (id == PEDAL_COUNT)
            {
                id = PEDAL_ID_INVALID;
            }
            else if (id == PEDAL_ID_INVALID)
            {
                id = 0;
            }

            Pedalboard_ChoosingTmpId = id;
        }
        else
        {
            Pedalboard_SelectNextControl();
        }
    }

    // preset selection, btnNext & prev
    if (Pedalboard_IgnoreInputCounter == 0)
    {
        u32 nextDuration = tick - Input_BtnDownTimestamps.next;
        u32 prevDuration = tick - Input_BtnDownTimestamps.prev;

        if (!INPUT_IS_BTN_PRESSED(in.btnPrev) && in.btnNext == INPUT_BTN_UP)
        {
            if (nextDuration < 1000)
            {
                Pedalboard_SelectNextPreset();
            }
        }
        else if (!INPUT_IS_BTN_PRESSED(in.btnNext) && in.btnPrev == INPUT_BTN_UP)
        {
            if (prevDuration < 1000)
            {
                Pedalboard_SelectPrevPreset();
            }
        }

        if (in.btnNext == INPUT_BTN_HELD && nextDuration > 1000)
        {
        }
    }

    u32  rotaryBtnDuration   = tick - Input_BtnDownTimestamps.rotary;
    bool rotaryBtnShortPress = rotaryBtnDuration < 1000;

    Pedal_CommonData *pedal = Pedalboard_Pedals[Pedalboard_SelectedPedalIndex];

    // short press, toggle or edit preset name
    if (rotaryBtnShortPress)
    {
        // edit preset name
        if (in.rotaryBtn == INPUT_BTN_DOWN && Pedalboard_PresetTextSelected)
        {
            TextEdit_SetEditString(Pedalboard_ActivePreset->name, PEDALBOARD_PRESET_MAX_NAME_LENGTH);
            UI_CurrentScreenId = UI_SCR_TEXT_EDIT;
        }
        // toggle pedal
        else if (pedal && !editingBoard && Pedalboard_IgnoreInputCounter == 0 && in.rotaryBtn == INPUT_BTN_UP)
        {
            // XOR = conditional flip, toggle active pedal
            Pedalboard_ActivePreset->activePedals ^= 1 << Pedalboard_SelectedPedalIndex;
        }
    }

    // pedal choosing
    if (in.rotaryBtn == INPUT_BTN_DOWN && editingBoard)
    {
        if (Pedalboard_ChoosingPedal)
        {
            // end of choosing
            Pedalboard_InsertNew(Pedalboard_SelectedPedalIndex, Pedalboard_ChoosingTmpId);
        }
        else
        {
            // start of choosing
            Pedalboard_ChoosingTmpId = pedal ? pedal->id : PEDAL_ID_INVALID;
        }

        Pedalboard_ChoosingPedal = !Pedalboard_ChoosingPedal;
    }

    // pedal edit
    if (longEnoughInScreen && in.rotaryBtn == INPUT_BTN_HELD && !rotaryBtnShortPress && !editingBoard && !Pedalboard_ChoosingPedal && pedal)
    {
        UI_CurrentScreenId = UI_SCR_PEDAL_EDIT;
    }

    // ignore counter management
    if (Pedalboard_IgnoreInputCounter)
    {
        if (in.btnPrev == INPUT_BTN_UP || in.btnNext == INPUT_BTN_UP || in.rotaryBtn == INPUT_BTN_UP)
        {
            Pedalboard_IgnoreInputCounter--;
        }
    }
}

void Pedalboard_StateSerialize(void **outBufPtr)
{
    u32 idSize    = sizeof(PedalId) * PEDALBOARD_PEDAL_COUNT;
    u32 allocSize = idSize;

    for (int i = 0; i < PEDALBOARD_PEDAL_COUNT; ++i)
    {
        Pedal_CommonData *pedal = Pedalboard_Pedals[i];
        if (!pedal)
        {
            continue;
        }

        PedalId          id = pedal->id;
        Pedal_Blueprint *bp = Pedal_Registry[id].blueprint;

        allocSize += bp->funcSerialize(NULL, NULL);
    }

    void *buf       = malloc(allocSize);
    void *bufIdPtr  = buf;
    void *bufDatPtr = buf + idSize;
    *outBufPtr      = buf;


    for (int i = 0; i < PEDALBOARD_PEDAL_COUNT; ++i)
    {
        Pedal_CommonData *pedal = Pedalboard_Pedals[i];
        if (pedal)
        {
            bufIdPtr += IO_Write_PedalId(pedal->id, bufIdPtr);

            Pedal_Blueprint *bp = Pedal_Registry[pedal->id].blueprint;

            bufDatPtr += bp->funcSerialize(pedal, bufDatPtr);
        }
        else
        {
            bufIdPtr += IO_Write_PedalId(PEDAL_ID_INVALID, bufIdPtr);
        }
    }
}

void Pedalboard_StateDeserialize(void *inBuf)
{
    Pedalboard_ClearAll();

    void *tmp = inBuf;
    for (int i = 0; i < PEDALBOARD_PEDAL_COUNT; ++i, tmp += sizeof(PedalId))
    {
        PedalId id = IO_ReadToVal_PedalId(tmp);
        if (id == PEDAL_ID_INVALID)
        {
            continue;
        }

        Pedalboard_InsertNew(i, id);
    }

    for (int i = 0; i < PEDALBOARD_PEDAL_COUNT; ++i)
    {
        Pedal_CommonData *pedal = Pedalboard_Pedals[i];
        if (!pedal)
        {
            continue;
        }

        Pedal_Blueprint *bp = Pedal_Registry[pedal->id].blueprint;
        tmp += bp->funcDeserialize(pedal, tmp);
    }
}

void Pedalboard_SelectNextPreset()
{
    Pedalboard_ActivePreset++;
    if (Pedalboard_ActivePreset >= Pedalboard_Presets + PEDALBOARD_PRESET_COUNT)
    {
        Pedalboard_ActivePreset = Pedalboard_Presets;
    }
}

void Pedalboard_SelectPrevPreset()
{
    Pedalboard_ActivePreset--;
    if (Pedalboard_ActivePreset < Pedalboard_Presets)
    {
        Pedalboard_ActivePreset = Pedalboard_Presets + PEDALBOARD_PRESET_COUNT - 1;
    }
}
