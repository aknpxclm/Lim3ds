#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <time.h>
#include "Sinner_Enemy_defin.h"
#include "CombatFunctions.h"
#include "LoadCharac.h"
#include "CombatRen.h"
#include "LobbyRend.h"

//max sprites is 768

static C2D_SpriteSheet menuSpriteSheet;
static Sprite MenuSprites[20];

static C2D_ImageTint DarkenBGtint;

static char *LoadPath = NULL;
static SkillInfo *SkillBuf = NULL;

/// @brief Initialises the Menu sprites from a spritesheet and tints for the background
int initMain_M()
{
    C2D_PlainImageTint(&DarkenBGtint, C2D_Color32f(0.0f, 0.0f, 0.0f, 1.0f), 0.425f);

    size_t NumMenuSpr = 0;
    menuSpriteSheet = C2D_SpriteSheetLoad("romfs:/gfx/menu.t3x");
    if (!menuSpriteSheet) svcBreak(USERBREAK_PANIC);

    NumMenuSpr = C2D_SpriteSheetCount(menuSpriteSheet);

    for(int x = 0; x < NumMenuSpr; x++){
        Sprite *Menusprite = &MenuSprites[x];
        C2D_SpriteFromSheet(&Menusprite->spr, menuSpriteSheet, x/*sprite index in the sheet*/);
        C2D_SpriteSetCenter(&Menusprite->spr, 0.1f, 0.1f);
        C2D_SpriteSetPos(&Menusprite->spr, 30/*X position*/, 20/*Y position*/);
        C2D_SpriteSetRotation(&Menusprite->spr, 0);
        C2D_SpriteSetScale(&Menusprite->spr, 1/*X scale*/, 1/*Y scale*/);
    }
    C2D_SpriteSetPos(&MenuSprites[LobbyBot].spr, -10, 20); //set bottom lobby png pos

    LoadPath = allocPathBuf();
    SkillBuf = skillInfoBuf();
    if(LoadPath == NULL || SkillBuf == NULL) return 1;
    
    return 0;
}

/// @brief Draws the background of the menus
/// @param screen Enum for what screen the function should render
/// @param MenuPosition Which menu to render
/// @param TintBG To check if the background should be tinted
void drawMain_S(gfxScreen_t screen, u8 MenuPosition, u8 *TintBG)
{
    switch(screen)
    {
        case GFX_TOP:
        switch(MenuPosition)
        {
            case StartMen:
            C2D_DrawSprite(&MenuSprites[Loading].spr); //"Loading screen"
            break;

            case MainMen:
            if(*TintBG) C2D_DrawSpriteTinted(&MenuSprites[LobbyTop].spr, &DarkenBGtint);
            else C2D_DrawSprite(&MenuSprites[LobbyTop].spr);
            break;
        }
        break;

        case GFX_BOTTOM:
        if(*TintBG) C2D_DrawSpriteTinted(&MenuSprites[LobbyBot].spr, &DarkenBGtint);
        else C2D_DrawSprite(&MenuSprites[LobbyBot].spr);
        break;
    }
}

/// @brief Draws the submenus for stage selects, team selection and the dialogue example
/// @param screen Enum for what screen the function should render
/// @param kDown Keys down in a frame
/// @param kUp Keys up in a frame
/// @param LoadPath Allocated memory for the path for loading
/// @param SkillBuf SkillInfo buffer for sinner loading
/// @param Sinner Sinner character struct
/// @param Enemy Enemy character struct
/// @param MenuPos 
/// @param MainSubPos 
/// @param TintBG Flags if the BG should be tinted
/// @param BossCharInit Flags if a boss stage is being selected
void subMain(u32 kDown, u32 kUp, Characters *Sinner, Characters *Enemy ,u8 *MenuPos, u8 *MainSubPos, u8 *TintBG, u8 *BossCharInit)
{
    static bool UserInDeepSelect = false;
    static u8 CursorPos = 0;
    static u16 IdToload = 0;
    static u16 TotalSinIdsInGame = 1; //total unique identities that can be loaded into a sinner slot (5)

    static TimeRecorder InputTime = {0, 0, 20};
    // Time when KEY_A was pressed to enter menu selection
    // Time when KEY_A was pressed to select options within a menu
    // 20 - Delay

    if(kDown & KEY_A && !UserInDeepSelect)
    {
        UserInDeepSelect = true;
        CursorPos = 0;
        if(*MainSubPos == 2) *TintBG = 1;
        InputTime.InitialTimeMs = osGetTime();
    }
    if(kDown & KEY_B)
    {
        UserInDeepSelect = false;
        CursorPos = 0;
        if(*MainSubPos == 2) *TintBG = 0;
    }
    if(!UserInDeepSelect)
    {
        if(kDown & KEY_R && *MainSubPos < 2) *MainSubPos += 1;
        if(kDown & KEY_L && *MainSubPos > 0) *MainSubPos -= 1;
    }
    
    switch(*MainSubPos)
    {
        case 0: //"Tutorial" / Dialogue showcase
        if(kDown & KEY_A) *MenuPos = Dialogue_eg;
        break;

        case 1: //Team Select
        if(UserInDeepSelect)
        { //CursorPos represents which sinner its pointing to load
            if(kDown & KEY_DRIGHT && CursorPos < 4) CursorPos += 1;
            if(kDown & KEY_DLEFT && CursorPos > 0) CursorPos -= 1;
            if(kDown & KEY_DUP && IdToload < TotalSinIdsInGame) IdToload += 1;
            if(kDown & KEY_DDOWN && IdToload > 0) IdToload -= 1;

            if(kUp & KEY_X)
            {
                Sinner[CursorPos].Char_ID = IdToload; //set Identity id num
                charIdPath(IdToload, LoadPath);
                loadSinInfo(SkillBuf, LoadPath);
                passInSkillInfo(Sinner[CursorPos].Skill, SkillBuf);
                loadSinnerSheet(CursorPos, IdToload);
                IdToload = 0;
            }
        }
        break;

        case 2: //Stage select
        if(UserInDeepSelect)
        {
            if(kDown & KEY_DRIGHT && CursorPos < 1) CursorPos += 1;
            if(kDown & KEY_DLEFT && CursorPos > 0) CursorPos -= 1;

            if(kDown & KEY_A )
            {
                InputTime.CurrentTimeMs = osGetTime(); //delay between entering deep select and combat
                if(InputTime.CurrentTimeMs > InputTime.InitialTimeMs + InputTime.ElapsedTimeMs)
                {
                    *BossCharInit = CursorPos;
                    switch(CursorPos)
                    {
                        case 0:
                        break;

                        case 1:
                        setUpBoss(Enemy, *BossCharInit);
                        initEnemySheets();
                        *MenuPos = CombatMen;
                        freeMain_M();
                        break;
                    }
                }
            }
        }
        if(CursorPos == 0) C2D_SpriteSetScale(&MenuSprites[BattleStageBack].spr, 0.423, 0.423);
        else C2D_SpriteSetScale(&MenuSprites[BattleStageBack].spr, 0.41, 0.41);
        C2D_SpriteSetPos(&MenuSprites[BattleStageBack].spr, 40, 27);
        C2D_DrawSprite(&MenuSprites[BattleStageBack].spr);

        if(CursorPos == 1) C2D_SpriteSetScale(&MenuSprites[BattleStageBack].spr, 0.423, 0.423);
        else C2D_SpriteSetScale(&MenuSprites[BattleStageBack].spr, 0.41, 0.41);
        C2D_SpriteSetPos(&MenuSprites[BattleStageBack].spr, 230, 27);
        C2D_DrawSprite(&MenuSprites[BattleStageBack].spr);
        break;
    }
}

/// @brief Frees the menu spritesheet
void freeMain_M()
{
    C2D_SpriteSheetFree(menuSpriteSheet);
    if(LoadPath != NULL || SkillBuf != NULL) freeSkillFileInfo(LoadPath, SkillBuf);

    LoadPath = NULL;
    SkillBuf = NULL;
}


