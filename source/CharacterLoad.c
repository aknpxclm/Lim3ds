#include <3ds.h>
#include <stdio.h>
#include "Sinner_Enemy_defin.h"
#include "cJSON.h"

int parseCharacter(u16 idnum, Characters *sinner)
{
    char buffer[2028];

    FILE *jsonfile = fopen("romfs:/IDs/", "r");
    fread(buffer, sizeof(char), sizeof(buffer) - 1, jsonfile);
    fclose(jsonfile);

    cJSON *root = cJSON_Parse(buffer);
    cJSON *id = cJSON_GetObjectItem(root, "id");
    if(cJSON_IsNumber(id) && idnum == id->valueint) sinner->Char_ID = id->valueint;
    cJSON *health = cJSON_GetObjectItem(root, "health");
    if(cJSON_IsNumber(health)) sinner->Health = health->valueint;
    cJSON *skill = cJSON_GetObjectItem(root, "skill");

    for(u8 i = 0; i < 3; i++)
    {
        cJSON *skillrank = cJSON_GetArrayItem(skill, i);

        cJSON *coins = cJSON_GetObjectItem(skillrank, "coins");
        if(cJSON_IsNumber(coins)) sinner->Skill[i].coins = coins->valueint;
        cJSON *base = cJSON_GetObjectItem(skillrank, "base");
        if(cJSON_IsNumber(base)) sinner->Skill[i].Skillbase = base->valueint;
        cJSON *power = cJSON_GetObjectItem(skillrank, "power");
        if(cJSON_IsNumber(power)) sinner->Skill[i].SkillcoinPow = power->valueint;
    }

    cJSON *defence = cJSON_GetArrayItem(skill, 3);

    cJSON *coins = cJSON_GetObjectItem(defence, "coins");
    if(cJSON_IsNumber(coins)) sinner->Skill[3].coins = coins->valueint;
    cJSON *base = cJSON_GetObjectItem(defence, "base");
    if(cJSON_IsNumber(base)) sinner->Skill[3].Skillbase = base->valueint;
    cJSON *type = cJSON_GetObjectItem(defence, "type");
    if(cJSON_IsNumber(type) && type->valueint != 0) sinner->Skill[3].SkillcoinPow = type->valueint;

    cJSON_Delete(root);
}