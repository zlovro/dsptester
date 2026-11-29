//
// Created by lovro on 28.11.2026..
// Copyright (c) 2026 lovro. All rights reserved.
//

#ifndef TEXTEDIT_H
#define TEXTEDIT_H

extern char TextEdit_EditBuf[];

void TextEdit_SetEditString(char* str, int padLen);
void TextEdit_Draw();
void TextEdit_HandleInput();
void TextEdit_Apply();

#endif //TEXTEDIT_H
