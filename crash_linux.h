#ifndef CRASH_LINUX
#define CRASH_LINUX

#ifdef __linux__

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void onSignal( int signal)
{
    char output[1000] = {0};
    char number[20] = {0};

    strcat( output, "Error: signal ");
    sprintf(number, "%d", signal);
    strcat( output, number);
    strcat( output, " detected.\n");
    strcat( output, "Terminating with SIGTERM...\n");

    FILE* f = fopen("crash.txt", "wb+" );
    fwrite(output, strlen(output) + 1, 1, f);
    fclose(f);

    raise(SIGTERM);
}

void crashCatch()
{
    signal( SIGINT, onSignal );
    signal( SIGSEGV, onSignal );
    signal( SIGHUP, onSignal );
    signal( SIGSTKFLT, onSignal );
    signal( SIGSYS, onSignal );
    signal( SIGFPE, onSignal );
}


#endif // #ifdef __linux__

#endif // CRASH_LINUX

