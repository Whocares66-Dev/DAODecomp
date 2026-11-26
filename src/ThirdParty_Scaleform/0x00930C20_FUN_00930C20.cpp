#include "gfx/GASUnknown_00930C00.h"

// Restores the saved ActionScript logger on the environment.
// FUNCTION: 0x00930C20
GASUnknown_00930C00::~GASUnknown_00930C00()
{
    pEnv->SetASLogger(pOldLogger);
}
