#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "Sinner_Enemy_defin.h"
#include "LoadCharac.h"
#include "Spritesheetload.h"
#include "CombatRen.h"

//sprite animation example from http://www.nyankolab.com/

static CharSprites SinnerSpr[5];
static CharSprites EnemySpr[3];

static const u64 GFXRefreshMs = 33U/*ms*/; //refresh graphics 30 times a second for 30fps

// bridge functions to separate spritesheets from rendering

void addSinnersheets(u8 SinnerToloadOn, u8 SinnerSheetId)
{
    loadSinnerSheet(SinnerToloadOn, SinnerSheetId, SinnerSpr);
}

void addEnemysheets(bool *IsBoss)
{
    loadEnemySheets(IsBoss, EnemySpr);
}

void freeSheets(bool *BossOrRegular)
{
    freeSpriteSheets_Combat(BossOrRegular, SinnerSpr, EnemySpr);
}


/// @brief Check if any sinner ids are the same, if there are any reject turnstart
/// @param Sinners 
/// @return 0 if none have th same id
u8 checkSinnerID(Characters Sinners[])
{
    for(u8 i = 0; i < 5; i++)
    {
        for(u8 j = 0; j < 5; j++)
        {
            if(Sinners[i].Char_ID == Sinners[j].Char_ID) return 1;
        }
    }
    return 0;
}

/// @brief Load all the Sprites in the spritesheets into the individual sprite handles
void initCombat_S()
{
    size_t NumSprites = 0;
    for(int i = 0; i < 5; i++)
    {
        SinnerSpr[i].MiscSpritesEnd = 3;
        NumSprites += C2D_SpriteSheetCount(SinnerSpr[i].CombatSheetMisc);
        NumSprites += C2D_SpriteSheetCount(SinnerSpr[i].CombatSheetS1);
        NumSprites += C2D_SpriteSheetCount(SinnerSpr[i].CombatSheetS2);
        NumSprites += C2D_SpriteSheetCount(SinnerSpr[i].CombatSheetS3);

        for(int j = 0; j < NumSprites; j++)
        {
            Sprite *CharSpr = &SinnerSpr[i].CombatSpr[j];
            if(j < SinnerSpr[i].MiscSpritesEnd) C2D_SpriteFromSheet(&CharSpr->spr, SinnerSpr[i].CombatSheetMisc, j);
            else if(j >= SinnerSpr[i].MiscSpritesEnd && j < SinnerSpr[i].SkillOne[1]) C2D_SpriteFromSheet(&CharSpr->spr, SinnerSpr[i].CombatSheetS1, j - SinnerSpr[i].MiscSpritesEnd);
            else if(j >= SinnerSpr[i].SkillOne[1] && j < SinnerSpr[i].SkillTwo[1]) C2D_SpriteFromSheet(&CharSpr->spr, SinnerSpr[i].CombatSheetS2, j - SinnerSpr[i].SkillOne[1]);
            else if(j >= SinnerSpr[i].SkillTwo[1] && j < SinnerSpr[i].SkillThree[1]) C2D_SpriteFromSheet(&CharSpr->spr, SinnerSpr[i].CombatSheetS3, j - SinnerSpr[i].SkillTwo[1]);
            C2D_SpriteSetCenter(&CharSpr->spr, 0.1f, 0.1f);
            C2D_SpriteSetPos(&CharSpr->spr, 0, 0);
            C2D_SpriteSetRotation(&CharSpr->spr, 0);
            C2D_SpriteSetScale(&CharSpr->spr, 1, 1);
        }
        NumSprites = 0;
    }
}

/// @brief Calculate the total frames of skills / idle animations excluding other combat sprites
/// @param TotalFrames Stores the frame data for rendering
/// @param AtkOrder Skill rank being used in the turn for each sinner
void getTotalFrames(CharSprites TotalFrames[], u8 AtkOrder[][2])
{
    for(int i = 0; i < 5; i++)
    {
        TotalFrames[i].Frame.Idle = SinnerSpr[i].Idle[1] - SinnerSpr[i].Idle[0];
        switch(AtkOrder[0][i])
        {
            case 1:
            TotalFrames[i].Frame.SkillUsed = SinnerSpr[i].SkillOne[1] - SinnerSpr[i].SkillOne[0];
            break;
            
            case 2:
            TotalFrames[i].Frame.SkillUsed = SinnerSpr[i].SkillTwo[1] - SinnerSpr[i].SkillTwo[0];
            break;

            case 3:
            TotalFrames[i].Frame.SkillUsed = SinnerSpr[i].SkillThree[1] - SinnerSpr[i].SkillThree[0];
            break;
        }   
    }
}

/// @brief This handles the skill animations idle and movement of top screens sprites only
/// @param Time_t Records the time for when sprite need to be changed for animations
/// @param CurrentSinner Current sinner to render
/// @param InCombatOrGFX Checks if the idle or skill animations if needed to render
/// @param AtkOrder Skill rank to be used this turn
/// @param SinnerPositions Contains positions to render idle sinners at
void renderingCombat_S(TimeRecorder *Time_t, u16 *CurrentSinner, u8 *InCombatOrGFX, u8 AtkOrder[][2], float SinnerPositions[][2])
{
    u8 FrameIndexSin[5] = {0};
    u8 FrameIndexEn[5] = {0};

    if(SinnerSpr[0].Frame.Idle == 0 || FrameIndexSin[0] == 0) getTotalFrames(SinnerSpr, AtkOrder);

    switch(*InCombatOrGFX)
    {
        case GFX: //idle
        Time_t->CurrentTimeMs = osGetTime();
        Time_t->ElapsedTimeMs += (Time_t->CurrentTimeMs - Time_t->InitialTimeMs);
        if(Time_t->ElapsedTimeMs >= GFXRefreshMs)
        {
            Time_t->ElapsedTimeMs -= GFXRefreshMs; //reset elapsed time
            for(int i = 0; i < 5; i++)
            {
                C2D_SpriteSetPos(&SinnerSpr[i].CombatSpr[SinnerSpr[i].Idle[0] + FrameIndexSin[i]].spr, SinnerPositions[i][0], SinnerPositions[i][1]);
                C2D_DrawSprite(&SinnerSpr[0].CombatSpr[SinnerSpr[0].Idle[0] + FrameIndexSin[0]].spr);
                FrameIndexSin[i] = (FrameIndexSin[i] + 1) % SinnerSpr[i].Frame.Idle;
            }                
            
            Time_t->InitialTimeMs = osGetTime(); //set new initial time
        }
        else
        {
            for(int j = 0; j < 5; j++)
            {
                C2D_SpriteSetPos(&SinnerSpr[j].CombatSpr[SinnerSpr[j].Idle[0] + FrameIndexSin[j]].spr, SinnerPositions[j][0], SinnerPositions[j][1]);
                C2D_DrawSprite(&SinnerSpr[j].CombatSpr[SinnerSpr[j].Idle[0] + FrameIndexSin[j]].spr);
            }
        }
        break;

        case CombatGFX:
        //SkillSprites = C2D_SpriteSheetCount(/*NO SKILL SHEETS YET*/); load winning character's sprite animation

        Time_t->CurrentTimeMs = osGetTime();
        Time_t->ElapsedTimeMs += (Time_t->CurrentTimeMs - Time_t->InitialTimeMs);
        if(Time_t->ElapsedTimeMs >= GFXRefreshMs)
        {
            Time_t->ElapsedTimeMs -= GFXRefreshMs; //reset elapsed time
            //draw current frame index of the animation
            if(FrameIndexSin[*CurrentSinner] != SinnerSpr[*CurrentSinner].Frame.SkillUsed) FrameIndexSin[*CurrentSinner] += 1;
            Time_t->InitialTimeMs = osGetTime(); //set new initial time
        }
        else
        {
            //draw current frame index of the animation
        }
        if(FrameIndexSin[*CurrentSinner] == SinnerSpr[*CurrentSinner].Frame.SkillUsed){
            FrameIndexSin[*CurrentSinner] = 0;
            //do next clash for the next sinner
            *InCombatOrGFX = Combat;
            *CurrentSinner += 1;
        }
        break;

    }
}

/// @brief Clears info of a previous animation
void deInitSpriteInfo()
{
    for(int i = 0; i < 5; i++)
    {
        SinnerSpr[i].Frame.Idle = 0;
        SinnerSpr[i].Frame.SkillUsed = 0;
    } 
}