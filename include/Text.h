#include <stdbool.h>
#include "Sinner_Enemy_defin.h"

#ifndef TEXT_H_
#define TEXT_H_

int createTexBuf();
void sinnerTex(Characters Sinner[]);
void enemyTex(bool *IsBoss, Characters Enemy[]);

void lobbyScrollingText(u8 MenuPos, u8 *MainSubPos, TimeRecorder *timeT);

size_t dialogueManager(u16 *Line, char Dialogue[]);
void textSceneBegin(u32 kUp, u16 *Line, size_t String, TimeRecorder *ScrollTime, char Dialogue[]);
void dialogueLog(u16 *Line, char formatlog[]);

void drawLog(char mainbuf[]);
u8 raiseTurnstartErrorFlag(u8 *Flags);
void turnStartErrResponce(u8 *Flag, TimeRecorder *timeT);
void freeTexBuf();

#endif