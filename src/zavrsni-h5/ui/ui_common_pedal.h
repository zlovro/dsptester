//
// Created by lovro on 22.11.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef PEDAL_COMMON_UI_H
#define PEDAL_COMMON_UI_H

#include <ui/ui_control.h>

typedef struct Pedal_UI_DefaultEditScreen
{
    Potentiometer *pots;
    Potentiometer *active;

    int potCount;

    bool selected;
} Pedal_UI_DefaultEditScreen;

// varargs = labels
void Pedal_UI_DefaultEditScreen_Init(Pedal_UI_DefaultEditScreen *scr, Potentiometer *pots, int count, ...);
void Pedal_UI_DefaultEditScreen_Draw(Pedal_UI_DefaultEditScreen *scr);
void Pedal_UI_DefaultEditScreen_HandleInput(Pedal_UI_DefaultEditScreen *scr);

#endif //PEDAL_COMMON_UI_H
