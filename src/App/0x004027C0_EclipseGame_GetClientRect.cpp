#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"



// FUNCTION: 0x004027C0
void* EclipseGame::GetClientRect(void* out)
{
    platform->GetClientRect((int *)(out));
    return out;
}
