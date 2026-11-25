#include "EclipseGame.h"
extern int g_addInsManager;
// FUNCTION: 0x004028F0
AddInsManager* EclipseGame::GetAddInManager()
{
    return (AddInsManager*)(&g_addInsManager);
}
