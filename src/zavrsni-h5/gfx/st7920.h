//
// Created by lovro on 24/03/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef ST7920_H
#define ST7920_H

#include <types.h>

#define ST7920_MONOSPACE false
#define ST7920_WIDTH 128
#define ST7920_HEIGHT 64

#define ST7920_ORIGIN_X 2
#define ST7920_ORIGIN_Y 2

#define ST7920_LINE_HEIGHT    9
#define ST7920_FONT_HEIGHT    8
#define ST7920_FONT_SPACING_X 1
#define ST7920_SPACE_WIDTH 3

#define ST7920_MAX_GLYPH_WIDTH 8

typedef unsigned char ST7920_Char;

#define ST7920_FONT_ICON_ARROW_LEFT ((ST7920_Char)0x01)
#define ST7920_FONT_ICON_ARROW_RIGHT ((ST7920_Char)0x02)
#define ST7920_FONT_ICON_ARROW_UP ((ST7920_Char)0x03)
#define ST7920_FONT_ICON_ARROW_DOWN ((ST7920_Char)0x04)

#define ST7920_FONT_ICON_OFF ((ST7920_Char)0x80)
#define ST7920_FONT_ICON_ON ((ST7920_Char)0x81)
#define ST7920_FONT_ICON_FOOT ((ST7920_Char)0x82)

#define ST7920_FONT_CHAR_EMPTY ((ST7920_Char)0xFF)

typedef pstruct
{
    u8 drawingStart : 3; // first column that isnt empty
    u8 drawingEndInc: 3; // last non empty column
    u8 rows[ST7920_MAX_GLYPH_WIDTH];
} ST7920_Glyph;

#define S (ST7920_Char*)

extern u8 ST7920_FrontBuf[64 * (7 + 32)];
extern u8 ST7920_BackBuf[1024];

extern const u8 ST7920_Font[];

#define ST7920_FontGlyphs ((ST7920_Glyph*) ST7920_Font)
#define ST7920_ClearBack() ARRAY_ZERO(ST7920_BackBuf)

extern int ST7920_CursorX, ST7920_CursorY;
extern int ST7920_WrapX;

extern bool ST7920_InvertColors;

void ST7920_Init();
void ST7920_BackToFront();

// void ST7920_SetOrigin(u8 x, u8 y);
void ST7920_Seek(u8 x, u8 y);

inline void ST7290_SetPixel(int x, int y, bool p);

void ST7920_DrawCircleOutline(int cx, int cy, int r);

void ST7920_DrawLineHorizontalEx(u8 x, u8 y, u8 length, bool dotted);
void ST7920_DrawLineVerticalEx(u8 x, u8 y, u8 length, bool dotted);

#define ST7920_DrawLineHorizontal(x, y, len) ST7920_DrawLineHorizontalEx(x, y, len, false)
#define ST7920_DrawLineHorizontalDotted(x, y, len) ST7920_DrawLineHorizontalEx(x, y, len, true)

#define ST7920_DrawLineVertical(x, y, len) ST7920_DrawLineVerticalEx(x, y, len, false)
#define ST7920_DrawLineVerticalDotted(x, y, len) ST7920_DrawLineVerticalEx(x, y, len, true)

void ST7920_DrawLineBresenham(int x0, int y0, int x1, int y1);

void ST7920_DrawRectangleOutlineEx(u8 x, u8 y, u8 width, u8 height, u8 thickness, bool cutCorners, bool dotted);

#define ST7920_DrawRectangleOutline(x, y, w, h, thickness) ST7920_DrawRectangleOutlineEx(x, y, w, h, thickness, false, false)
#define ST7920_DrawRectangleOutline1(x, y, w, h) ST7920_DrawRectangleOutlineEx(x, y, w, h, 1, false, false)

#define ST7920_DrawRectangleOutlineNoCorners(x, y, w, h, thickness) ST7920_DrawRectangleOutlineEx(x, y, w, h, thickness, true, false)
#define ST7920_DrawRectangleOutlineNoCorners1(x, y, w, h) ST7920_DrawRectangleOutlineEx(x, y, w, h, 1, true, false)

#define ST7920_DrawRectangleOutlineNoCornersDottedEx1(x, y, w, h, dotted) ST7920_DrawRectangleOutlineEx(x, y, w, h, 1, true, dotted)

#define ST7920_DrawRectangleOutlineNoCornersDotted1(x, y, w, h) ST7920_DrawRectangleOutlineEx(x, y, w, h, 1, true, true)
#define ST7920_DrawRectangleOutlineDotted1(x, y, w, h) ST7920_DrawRectangleOutlineEx(x, y, w, h, 1, false, true)

void ST7920_DrawChar(ST7920_Char chr);

void ST7920_DrawStringLen(ST7920_Char *str, u8 length);
void ST7920_DrawString(ST7920_Char *str);
void ST7920_DrawStringAtPos(ST7920_Char *str, int x, int y);
void ST7920_DrawStringAtPosRightJustified(ST7920_Char *str, int x, int y);
void ST7920_DrawStringLenCenteredInRect(ST7920_Char *str, u8 length, u8 x, u8 y, u8 width, u8 height, bool vertically, bool horizontally);
void ST7920_DrawStringCenteredInRect(ST7920_Char *str, int x, int y, int width, int height, bool vertically, bool horizontally);

inline int ST7920_GetGlyphWidth(ST7920_Glyph *g);
int        ST7920_GetStringWidth(ST7920_Char *str);

void ST7920_InvertRegion(int x0, int y0, int x1, int y1);

extern bool ST7920_DottedDefaultState;
extern int  ST7920_DottedOffset;

void ST7920_Printf(ST7920_Char *format, ...);
void ST7920_PrintfCenteredInRect(ST7920_Char *format, u8 x, u8 y, u8 width, u8 height, bool vertically, bool horizontally, ...);

static inline void ST7920_StringToSmallString(ST7920_Char *str)
{
    while (*str)
    {
        *(str++) -= 0x20;
    }
}

#endif //ST7920_H
