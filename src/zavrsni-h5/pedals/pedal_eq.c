//
// Created by lovro on 19/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedal_eq.h"

#include <assert.h>
#include <math.h>

#include "dsp.h"
#include "iohelper.h"
#include "audiofx/fx_eq.h"

#include <ui/ui_common.h>
#include <gfx/st7920.h>
#include <screens/pedalboard.h>
#include <stdio.h>

void Pedal_EqInit(Pedal_Eq *fx)
{
    Fx_EqInstance_Init(&fx->fxInstance);
}

void Pedal_EqDraw(Pedal_Eq *fx)
{
    constexpr int startX = UI_MARGIN_XY + 1;
    constexpr int startY = UI_MARGIN_XY + 1;

    constexpr int availableSpaceX = ST7920_WIDTH - 2 * startX;
    constexpr int avaiableSpaceY  = ST7920_HEIGHT - 2 * startY;

    constexpr int eqBandContainerHeight = avaiableSpaceY;

    constexpr int eqBandContainerWidth           = 28;
    constexpr int eqBandContainerTotalFreeSpaceX = availableSpaceX - PEDAL_FX_EQ_BAND_COUNT * eqBandContainerWidth;
    constexpr int eqBandContainerSpacingX        = (eqBandContainerTotalFreeSpaceX) / (PEDAL_FX_EQ_BAND_COUNT - 1);

    static_assert(eqBandContainerSpacingX > 0);

    constexpr int eqBandFaderHeight      = 41;
    constexpr int eqBandTextStartOffsetY = eqBandFaderHeight;
    constexpr int eqBandTextRectHeight   = eqBandContainerHeight - eqBandTextStartOffsetY;
    constexpr int textRectYTop           = startY + eqBandTextStartOffsetY;

    static_assert(eqBandTextRectHeight >= ST7920_LINE_HEIGHT);

    for (int i = 0, x = startX; i < PEDAL_FX_EQ_BAND_COUNT; ++i, x += eqBandContainerSpacingX)
    {
        Fx_EqBand band = fx->fxInstance.bands[i];

        ST7920_DrawRectangleOutlineNoCorners1(x, startY, eqBandContainerWidth, eqBandContainerHeight);

        ST7920_DrawStringCenteredInRect(band.freqLabel, x, textRectYTop, eqBandContainerWidth, eqBandTextRectHeight, true, true);

        // fader
        // ST7920_DrawRectangleOutlineDotted1(x, startY, eqBandContainerWidth, eqBandFaderHeight);

        int centerX = x + eqBandContainerWidth / 2;

        constexpr int faderLineStartY = startY + 2;
        constexpr int faderLineHeight = eqBandFaderHeight - 4;
        constexpr int faderLineEndY   = faderLineStartY + faderLineHeight - 1;

        constexpr int faderLineCenterY = faderLineStartY + 1 + faderLineHeight / 2;

        constexpr bool faderLineDotted = false;
        ST7920_DrawLineVerticalEx(centerX, faderLineStartY, faderLineHeight, faderLineDotted);

        constexpr int faderMinorLineLength = 3;

        int faderMinorLineX = centerX - faderMinorLineLength / 2;
        ST7920_DrawLineHorizontal(faderMinorLineX, faderLineStartY, faderMinorLineLength);
        ST7920_DrawLineHorizontal(faderMinorLineX, faderLineCenterY, faderMinorLineLength);
        ST7920_DrawLineHorizontal(faderMinorLineX, faderLineEndY, faderMinorLineLength);

        char small[4];
        sprintf(small, "%d", PEDAL_EQ_MAX_DB);
        ST7920_StringToSmallString(small);

        ST7920_DrawStringAtPosRightJustified(small, faderMinorLineX - 1, faderLineStartY);

        sprintf(small, "%d", PEDAL_EQ_MIN_DB);
        ST7920_StringToSmallString(small);

        ST7920_DrawStringAtPosRightJustified(small, faderMinorLineX - 1, faderLineEndY - 7);

        ST7920_DrawStringAtPosRightJustified("\x10", faderMinorLineX - 1, faderLineCenterY - 4);

        x += eqBandContainerWidth;
    }
}

void Pedal_EqHandleInput(Pedal_Eq *fx)
{
}

void Pedal_EqProcessAudio(Pedal_Eq *fx)
{
    Fx_Eq(&fx->fxInstance);
}

static constexpr int PEDAL_EQ_SERIALIZATION_SIZE = PEDAL_FX_EQ_BAND_COUNT * (2 * sizeof(f32) + sizeof(u16));

u32 Pedal_EqSerialize(Pedal_Eq *fxIn, void *bufOut)
{
    if (fxIn)
    {
        auto bands = fxIn->fxInstance.bands;

        for (int i = 0; i < PEDAL_FX_EQ_BAND_COUNT; ++i)
        {
            Fx_EqBand band = bands[i];

            bufOut += IO_Write_f32(band.gain, bufOut);
            bufOut += IO_Write_f32(band.q, bufOut);

            bufOut += IO_Write_u16(band.freq, bufOut);
        }
    }

    return PEDAL_EQ_SERIALIZATION_SIZE;
}

u32 Pedal_EqDeserialize(Pedal_Eq *fxOut, void *bufIn)
{
    for (int i = 0; i < PEDAL_FX_EQ_BAND_COUNT; ++i)
    {
        Fx_EqBand band = {};

        bufIn += IO_ReadToPtr_f32(&band.gain, bufIn);
        bufIn += IO_ReadToPtr_f32(&band.q, bufIn);

        bufIn += IO_ReadToPtr_u16(&band.freq, bufIn);

        fxOut->fxInstance.bands[i] = band;
    }

    return PEDAL_EQ_SERIALIZATION_SIZE;
}

void Pedal_EqBandUpdate(Pedal_Eq *fx, int band, u16 freq, f32 gain, f32 q)
{
    Fx_EqBandUpdate(fx->fxInstance.bands + band, freq, gain, q);
}

void Pedal_EqBandUpdateByFreq(Pedal_Eq *fx, u16 searchFreq, f32 gain, f32 q)
{
    for (int i = 0; i < PEDAL_FX_EQ_BAND_COUNT; ++i)
    {
        Fx_EqBand *band = fx->fxInstance.bands + i;
        if (band->freq == searchFreq)
        {
            Fx_EqBandUpdate(band, searchFreq, gain, q);
            return;
        }
    }

    assert(false);
}
