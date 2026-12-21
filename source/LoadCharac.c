#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <time.h>
#include "Sinner_Enemy_defin.h"

#define BinDirLen 16 // "romfs:/LimChars/" excluding null terminator
#define Array_Column_Len 4

static size_t MaxLen = 0;

/// @brief Searches for the directory containing sinner skill info
/// @return String of the path to the folder
char *allocPathBuf()
{
    DIR *Lim3ds;
    struct dirent *entry;
    char *Path;
    int CurrentLen = 0;

    Lim3ds = opendir("romfs:/LimChars");
    if(Lim3ds == NULL) return NULL;

    while((entry = readdir(Lim3ds)) != NULL) //finds the length of the .bin file with the longest len
    {
        if(entry->d_type == DT_REG)
        {
            CurrentLen = strlen(entry->d_name);
            if(CurrentLen > MaxLen) MaxLen = CurrentLen + 1;
        } 
    }
    closedir(Lim3ds);

    Path = (char*)malloc(sizeof(char) * (MaxLen + BinDirLen));
    strncpy(Path, "romfs:/LimChars/", (MaxLen + BinDirLen));
    Path[MaxLen + BinDirLen] = '\0'; //end of allocated mem is null terminated

    return Path;
}

/// @brief creates a buffer to store SkillInfo data in when reading from a file
/// @return Pointer to the allocated memory
SkillInfo *skillInfoBuf()
{
    return (SkillInfo*)malloc(sizeof(SkillInfo) * Array_Column_Len); //skill struct arrays and extra to store defence skill data
}

/// @brief Copy skill info onto a Sinner SkillInfo struct from an Id
/// @param Sinner Character struct array of the Sinners
/// @param SkillBuf Skill buffer containing the Id info
/// @param LoadOnSin Sinner struct to the load the info on
void passInSkillInfo(SkillInfo *Skill, SkillInfo *SkillBuf)
{
    for(int i = 0; i < Array_Column_Len; i++)
    {
        Skill[i].coins = SkillBuf[i].coins; //can represent the type of defence skill in the fourth array for each sinner
        Skill[i].Skillbase = SkillBuf[i].Skillbase;
        Skill[i].SkillcoinPow = SkillBuf[i].SkillcoinPow;
    }
}

/// @brief Free the Path and Skill buffer
/// @param Path 
/// @param SkillBuf 
void freeSkillFileInfo(char *Path, SkillInfo *SkillBuf)
{
    free(SkillBuf);
    free(Path);
}