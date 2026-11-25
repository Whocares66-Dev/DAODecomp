#include "CClientExoApp.h"



#include <GameModeExplore.h>

// FUNCTION: 0x0070F090
bool GameModeExplore::AimObjectValid(unsigned int id, unsigned int arg)
{
    return ValidTarget(g_clientExoApp->GetObjectById(id), arg);
}
