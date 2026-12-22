#include <citro2d.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "3ds/services/fs.h"
#include "3ds/svc.h"
#include "CharacterLoad.h"
#include "cJSON.h"
#include "Spritesheetload.h"

static char paths[32][32] = {{NULL}, {"IshCap.json"}};

void loadSinnerSheet(u8 SinnerToloadOn, u8 SinnerSheetId, CharSprites *SinnerSpr)
{
    char root[64] = "romfs:/IDs/";
    char sheet[64] = "romfs:/gfx/";
    char sheetpaths[4][64];
    char file[2048];

    strncat(root, paths[SinnerSheetId], sizeof(root) - 1);
    
    FILE *characterfile = fopen(root, "r");
    fread(file, sizeof(char), sizeof(file) - 1, characterfile);
    fclose(characterfile);

    cJSON *base = cJSON_Parse(file);

    cJSON *misc = cJSON_GetObjectItem(base, "miscsheet");
    strncpy(sheetpaths[0], sheet, sizeof(sheetpaths[0]));
    strncat(sheetpaths[0], misc->valuestring, sizeof(sheetpaths[0]));

    SinnerSpr[SinnerToloadOn].CombatSheetMisc = C2D_SpriteSheetLoad(sheetpaths[0]); 
        if(!SinnerSpr[SinnerToloadOn].CombatSheetMisc) svcBreak(USERBREAK_PANIC);

    cJSON *skillarr = cJSON_GetObjectItem(base, "skill");
    
    for(u8 i = 0; i < 3; i++)
    {
        cJSON *skillsheets = cJSON_GetArrayItem(skillarr, i);
        cJSON *storedpath = cJSON_GetObjectItem(skillsheets, "sheet");

        strncpy(sheetpaths[i + 1], sheet, sizeof(sheetpaths[0]));
        strncat(sheetpaths[i + 1], storedpath->valuestring, sizeof(sheetpaths[0]));
    }

    SinnerSpr[SinnerToloadOn].CombatSheetS1 = C2D_SpriteSheetLoad(sheetpaths[1]);
        if(!SinnerSpr[SinnerToloadOn].CombatSheetS1) svcBreak(USERBREAK_PANIC);
    
    SinnerSpr[SinnerToloadOn].CombatSheetS2 = C2D_SpriteSheetLoad(sheetpaths[2]);
        if(!SinnerSpr[SinnerToloadOn].CombatSheetS2) svcBreak(USERBREAK_PANIC);
    
    SinnerSpr[SinnerToloadOn].CombatSheetS3 = C2D_SpriteSheetLoad(sheetpaths[3]);
        if(!SinnerSpr[SinnerToloadOn].CombatSheetS3) svcBreak(USERBREAK_PANIC);

    cJSON_Delete(base);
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