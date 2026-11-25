// Candidate for 0x004027E0 EclipseGame::SetDisplayMode.

#include "Eclipse/PlatformWin32.h"


#include "EclipseGame.h"


// FUNCTION: 0x004027E0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}
