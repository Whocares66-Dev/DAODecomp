// Candidate for 0x00401FC0 EclipseGame::ShutdownWorldDatabase.

#include "WorldDatabase.h"

#include "EclipseGame.h"


// FUNCTION: 0x00401FC0
bool EclipseGame::ShutdownWorldDatabase()
{
    WorldDatabase::DestroyInstance();
    return true;
}
