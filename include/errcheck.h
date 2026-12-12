#include <stdint.h>

#ifndef ERRCHECK_H_
#define ERRCHECK_H_

typedef enum
{
    menuspriteinit,
    textbuffercreate,
    seedstart,
    cJSONinit
}functions;

typedef struct 
{
    uint8_t initErr;
    uint8_t logErr;
    char *printErr;
}Logger;

int loginit(Logger *mainlog);
int logremove(Logger *mainlog);
int setcheckflag(Logger *mainlog, int result, int n);
int checkresults(Logger *mainlog, int n);

#endif