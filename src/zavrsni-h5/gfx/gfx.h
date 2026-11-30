//
// Created by lovro on 14/11/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef GFX_H
#define GFX_H

#include <types.h>

extern u32 GFX_FrameCounter;

void GFX_Init();
void GFX_PreDraw();
void GFX_Draw();

#endif //GFX_H
