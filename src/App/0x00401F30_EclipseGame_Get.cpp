#include "EclipseGame.h"
extern int g_eclipseGame;
// FUNCTION: 0x00401F30
EclipseGame* EclipseGame::Get()
{
    return (EclipseGame*)(g_eclipseGame);
}
