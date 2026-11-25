#include "ScriptCommand.h"
// Candidate for 0x00651770 ScriptCommand::PRELOADCHARGEN. Check: python tools/daocheck.py <this file>

void ForScript_PreloadCharGen();



// FUNCTION: 0x00651770
int ScriptCommand::PRELOADCHARGEN(int, int)
{
    ForScript_PreloadCharGen();
    return 0;
}
