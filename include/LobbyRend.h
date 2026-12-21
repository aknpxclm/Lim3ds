#include <3ds.h>
#include <stdbool.h>
#include "Sinner_Enemy_defin.h"

#ifndef LOBBYREND_H_
#define LOBBYREND_H_

int initMain_M();
void drawMain_S(gfxScreen_t screen, u8 MenuPosition, bool *TintBG);
void subMain(u32 kDown, u32 kUp, Characters *Sinner, Characters *Enemy ,u8 *MenuPos, u8 *MainSubPos, bool *TintBG, bool *BossCharInit);
void freeMain_M();

#endif