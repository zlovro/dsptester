//
// Created by lovro on 28.11.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "textedit.h"

#include <string.h>

#include <input.h>
#include <gfx/st7920.h>

char TextEdit_EditBuf[32] = {};

static int  TextEdit_CharIdx    = 0;
static int  TextEdit_EditBufLen = 0;
static bool TextEdit_IsEditing  = false;

static u32   TextEdit_FrameCounter = 0;
static char *TextEdit_Dst;

void TextEdit_SetEditString(char *str, int padLen)
{
    TextEdit_Dst = str;

    strcpy(TextEdit_EditBuf, str);

    int i = strlen(str);
    for (; i < padLen; ++i)
    {
        TextEdit_EditBuf[i] = ' ';
    }

    TextEdit_EditBufLen = padLen;
    TextEdit_EditBuf[i] = 0;
}

void TextEdit_Draw()
{
    int w = ST7920_GetStringWidth(TextEdit_EditBuf);
    int x = (ST7920_WIDTH - w) / 2;
    int y = (ST7920_HEIGHT - ST7920_FONT_HEIGHT) / 2;

    ST7920_DrawStringAtPos(TextEdit_EditBuf, x, y);

    int rectX = x;
    for (int i = 0; i < TextEdit_EditBufLen; ++i)
    {
        int gw       = ST7920_GetGlyphWidth(ST7920_FontGlyphs + TextEdit_EditBuf[i]);
        int newRectX = rectX + gw + ST7920_FONT_SPACING_X;

        if (i == TextEdit_CharIdx)
        {
            ST7920_Seek(rectX, y - ST7920_FONT_HEIGHT);
            ST7920_DrawChar(ST7920_FONT_ICON_ARROW_UP);

            ST7920_Seek(rectX, y + ST7920_FONT_HEIGHT + 3);
            ST7920_DrawChar(ST7920_FONT_ICON_ARROW_DOWN);

            if (!TextEdit_IsEditing || TextEdit_FrameCounter % 20 >= 10)
            {
                ST7920_DrawLineHorizontal(rectX, y + ST7920_LINE_HEIGHT, gw);
            }

            // ST7920_DrawLineHorizontalEx(rectX, y + ST7920_LINE_HEIGHT, gw, TextEdit_IsEditing);
        }

        rectX = newRectX;
    }

    TextEdit_FrameCounter++;
}

void TextEdit_HandleInput()
{
    InputData in = InputData_Data;

    if (in.rotaryDir == INPUT_DIR_L)
    {
        if (TextEdit_IsEditing)
        {
            int c = (int) TextEdit_EditBuf[TextEdit_CharIdx];
            if (c == 'a')
            {
                c = 'Z';
            }
            else if (c == 'A')
            {
                c = '9';
            }
            else if (c == '0')
            {
                c = ' ';
            }
            else
            {
                c--;
                if (c < ' ')
                {
                    c = 'z';
                }
            }

            TextEdit_EditBuf[TextEdit_CharIdx] = (char) c;
        }
        else
        {
            TextEdit_CharIdx--;
            if (TextEdit_CharIdx < 0)
            {
                TextEdit_CharIdx = TextEdit_EditBufLen - 1;
            }
        }
    }
    else if (in.rotaryDir == INPUT_DIR_R)
    {
        if (TextEdit_IsEditing)
        {
            int c = (int) TextEdit_EditBuf[TextEdit_CharIdx];
            if (c == ' ')
            {
                c = '0';
            }
            else if (c == 'Z')
            {
                c = 'a';
            }
            else if (c == '9')
            {
                c = 'A';
            }
            else
            {
                c++;
                if (c > 'z')
                {
                    c = ' ';
                }
            }

            TextEdit_EditBuf[TextEdit_CharIdx] = (char) c;
        }
        else
        {
            TextEdit_CharIdx++;
            if (TextEdit_CharIdx >= TextEdit_EditBufLen)
            {
                TextEdit_CharIdx = 0;
            }
        }
    }

    if (in.rotaryBtn == INPUT_BTN_DOWN)
    {
        TextEdit_IsEditing = !TextEdit_IsEditing;
    }
}

void TextEdit_Apply()
{
    strcpy(TextEdit_Dst, TextEdit_EditBuf);
}
