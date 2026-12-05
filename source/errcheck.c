#include <stdint.h>
#include <stdlib.h>
#include "errcheck.h"


int loginit(Logger *mainlog)
{
    mainlog->initErr = 0;
    mainlog->logErr = 0;
    mainlog->printErr = (char*)malloc(sizeof(char) * 100);
    return 0;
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
    if(!result)
    {
        switch(n)
        {
            case 1:

            break;
        }
    }
    return 0;
}