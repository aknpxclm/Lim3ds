#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "errcheck.h"

#define Errbuffer 512

int loginit(Logger *mainlog)
{
    mainlog->initErr = 0;
    mainlog->logErr = 0;
    mainlog->printErr = (char*)malloc(sizeof(char) * Errbuffer);
    strncpy(mainlog->printErr, "Initialisation info:\n", 100);
    return 0;
}

int logremove(Logger *mainlog)
{
    free(mainlog->printErr);
    if(mainlog->printErr == NULL) return 0;
    return 1;
}

int setcheckflag(Logger *mainlog, int result, int n)
{
    if(result == 1)
    {
        mainlog->initErr = mainlog->initErr | (1 << n);
    }
    return 0;
}

int checkresults(Logger *mainlog, int n)
{
    uint8_t result = (mainlog->initErr >> n) & 1;
    uint16_t logend = 0;
    if(result == 0) return 0;
    switch(n)
    {
        case menuspriteinit:
        strncat(mainlog->printErr, "menu sprites failed to load", Errbuffer);
        break;

        case textbuffercreate:
        strncat(mainlog->printErr, "text buffer failed to be created", Errbuffer);
        break;

        case seedstart:
        strncat(mainlog->printErr, "new seed failed", Errbuffer);
        break;

        case cJSONinit:
        strncat(mainlog->printErr, "cJSON failed to load object", Errbuffer);
        break;
    }
    for(int i = 0; mainlog->printErr[i] != '\0' && i < Errbuffer; i++)
    {
        logend = i;
    }
    if ((2 + logend) < Errbuffer) return 1;
    mainlog->printErr[logend + 1] = '\n';
    mainlog->printErr[logend + 2] = '\0';
    return 1;
}