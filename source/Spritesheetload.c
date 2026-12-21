#include <citro2d.h>
#include <stdbool.h>
#include <stdlib.h>
#include "Spritesheetload.h"

void loadSinnerSheet(u8 SinnerToloadOn, u8 SinnerSheetId, CharSprites *SinnerSpr)
{
    char PathMisc[64];
    char PathS1[64];
    char PathS2[64];
    char PathS3[64];

    switch(SinnerSheetId)
    {
        case 0:
        return;

        case 1:
        strncpy(PathMisc, "romfs:/gfx/IshCapMisc.t3x", sizeof(PathMisc));
        SinnerSpr[SinnerToloadOn].Idle[0] = 4;
        SinnerSpr[SinnerToloadOn].Idle[1] = 15;
        //SinnerSpr[SinnerToloadOn].Idle[2] = ;
        strncpy(PathS1, "romfs:/gfx/IshCapS1.t3x", sizeof(PathS1));
        SinnerSpr[SinnerToloadOn].SkillOne[0] = 16;
        SinnerSpr[SinnerToloadOn].SkillOne[1] = 28;
        //SinnerSpr[SinnerToloadOn].SkillOne[2] = ;
        strncpy(PathS2, "romfs:/gfx/IshCapS2.t3x", sizeof(PathS2));
        SinnerSpr[SinnerToloadOn].SkillTwo[0] = 29;
        SinnerSpr[SinnerToloadOn].SkillTwo[1] = 38;
        //SinnerSpr[SinnerToloadOn].SkillTwo[2] = ;
        strncpy(PathS3, "romfs:/gfx/IshCapS3.t3x", sizeof(PathS3));
        SinnerSpr[SinnerToloadOn].SkillThree[0] = 39;
        SinnerSpr[SinnerToloadOn].SkillThree[1] = 63;
        //SinnerSpr[SinnerToloadOn].SkillThree[2] = ;
        break;
    }
    SinnerSpr[SinnerToloadOn].CombatSheetMisc = C2D_SpriteSheetLoad(PathMisc); 
        if(!SinnerSpr[SinnerToloadOn].CombatSheetMisc) svcBreak(USERBREAK_PANIC);
    SinnerSpr[SinnerToloadOn].CombatSheetS1 = C2D_SpriteSheetLoad(PathS1);
        if(!SinnerSpr[SinnerToloadOn].CombatSheetS1) svcBreak(USERBREAK_PANIC);
    SinnerSpr[SinnerToloadOn].CombatSheetS2 = C2D_SpriteSheetLoad(PathS2);
        if(!SinnerSpr[SinnerToloadOn].CombatSheetS2) svcBreak(USERBREAK_PANIC);
    SinnerSpr[SinnerToloadOn].CombatSheetS3 = C2D_SpriteSheetLoad(PathS3);
        if(!SinnerSpr[SinnerToloadOn].CombatSheetS3) svcBreak(USERBREAK_PANIC);
}

void loadEnemySheets(bool *IsBoss, CharSprites *EnemySpr)
{
    const char EnemySheets[4][4][64] =  
    {{"romfs:/gfx/BossMisc", "romfs:/gfx/BossS1", "romfs:/gfx/BossS2", "romfs:/gfx/BossS3"}, \
     {"romfs:/gfx/EnType1Misc", "romfs:/gfx/EnType1S1", "romfs:/gfx/EnType1S2", "romfs:/gfx/EnType1S3"}, \
     {"romfs:/gfx/EnType2Misc", "romfs:/gfx/EnType2S1", "romfs:/gfx/EnType2S2", "romfs:/gfx/EnType2S3"}, \
     {"romfs:/gfx/EnType3Misc", "romfs:/gfx/EnType3S1", "romfs:/gfx/EnType3S2", "romfs:/gfx/EnType3S3"}};
    
    if(*IsBoss)
    {
        EnemySpr[0].CombatSheetMisc = C2D_SpriteSheetLoad(EnemySheets[0][0]);
            if(!EnemySpr[0].CombatSheetMisc) svcBreak(USERBREAK_PANIC);
        EnemySpr[0].CombatSheetS1 = C2D_SpriteSheetLoad(EnemySheets[0][1]);
            if(!EnemySpr[0].CombatSheetS1) svcBreak(USERBREAK_PANIC);
        EnemySpr[0].CombatSheetS2 = C2D_SpriteSheetLoad(EnemySheets[0][2]);
            if(!EnemySpr[0].CombatSheetS2) svcBreak(USERBREAK_PANIC);
        EnemySpr[0].CombatSheetS3 = C2D_SpriteSheetLoad(EnemySheets[0][3]);
            if(!EnemySpr[0].CombatSheetS3) svcBreak(USERBREAK_PANIC);
    }
    else
    {
        for(int i = 0; i < 3; i++)
        {
            EnemySpr[i].CombatSheetMisc = C2D_SpriteSheetLoad(EnemySheets[i + 1][0]);
                if(!EnemySpr[i].CombatSheetMisc) svcBreak(USERBREAK_PANIC);
            EnemySpr[i].CombatSheetS1 = C2D_SpriteSheetLoad(EnemySheets[i + 1][1]);
                if(!EnemySpr[i].CombatSheetS1) svcBreak(USERBREAK_PANIC);
            EnemySpr[i].CombatSheetS2 = C2D_SpriteSheetLoad(EnemySheets[i + 1][2]);
                if(!EnemySpr[i].CombatSheetS2) svcBreak(USERBREAK_PANIC);
            EnemySpr[i].CombatSheetS3 = C2D_SpriteSheetLoad(EnemySheets[i + 1][3]);
                if(!EnemySpr[i].CombatSheetS3) svcBreak(USERBREAK_PANIC);
        }
    }
}

void freeSpriteSheets_Combat(bool *IsBoss, CharSprites *SinnerSpr, CharSprites *EnemySpr)
{
    if(EnemySpr != NULL)
    {
        for(int i = 0; i < 5; i++)
        {
            C2D_SpriteSheetFree(SinnerSpr[i].CombatSheetMisc);
            C2D_SpriteSheetFree(SinnerSpr[i].CombatSheetS1);
            C2D_SpriteSheetFree(SinnerSpr[i].CombatSheetS2);
            C2D_SpriteSheetFree(SinnerSpr[i].CombatSheetS3);
        }
        if(*IsBoss)
        {
            C2D_SpriteSheetFree(EnemySpr->CombatSheetMisc);
            C2D_SpriteSheetFree(EnemySpr->CombatSheetS1);
            C2D_SpriteSheetFree(EnemySpr->CombatSheetS2);
            C2D_SpriteSheetFree(EnemySpr->CombatSheetS3);
        }
        else
        {
            for(int j = 0; j < 3; j++)
            {
                C2D_SpriteSheetFree(EnemySpr[j].CombatSheetMisc);
                C2D_SpriteSheetFree(EnemySpr[j].CombatSheetS1);
                C2D_SpriteSheetFree(EnemySpr[j].CombatSheetS2);
                C2D_SpriteSheetFree(EnemySpr[j].CombatSheetS3);
            }
        }
        free(EnemySpr);
        EnemySpr = NULL;
    }
}