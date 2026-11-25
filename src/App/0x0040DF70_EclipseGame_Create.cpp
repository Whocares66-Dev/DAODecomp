// Candidate for 0x0040DF70 EclipseGame::Create.

#include "EclipseGame.h"

extern EclipseGame* g_eclipseGame;

// FUNCTION: 0x0040DF70
void* EclipseGame::Create(void* platform)
{
    EclipseGame* p = new EclipseGame((Eclipse::PlatformWin32 *)(platform));
    g_eclipseGame = p;
    return p;
}
