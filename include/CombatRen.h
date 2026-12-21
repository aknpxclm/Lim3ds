#include <citro2d.h>
#include <stdbool.h>
#include "Sinner_Enemy_defin.h"
#include "Spritesheetload.h"

#ifndef COMBSPRITEREN_H_
#define COMBSPRITEREN_H_

void allocEnemysheets(bool *IsBoss);
void addSinnersheets(u8 SinnerToloadOn, u8 SinnerSheetId);
void addEnemysheets(bool *IsBoss);
void freeSheets(bool *BossOrRegular);

u8 checkSinnerID(Characters Sinners[]);
void initCombat_S(void);
void getTotalFrames(CharSprites TotalFrames[], u8 AtkOrder[][2]);
void deInitSpriteInfo(void);
void renderingCombat_S(TimeRecorder *Time_t, u16 *CurrentSinner, u8 *InCombatOrGFX, u8 AtkOrder[][2], float SinnerPositions[][2]);

#endif