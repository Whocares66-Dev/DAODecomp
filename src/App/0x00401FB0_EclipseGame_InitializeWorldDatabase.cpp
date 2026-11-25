// Candidate for 0x00401FB0 EclipseGame::InitializeWorldDatabase. Check: python tools/daocheck.py <this file>

#include "WorldDatabase.h"

#include "EclipseGame.h"


// FUNCTION: 0x00401FB0
bool EclipseGame::InitializeWorldDatabase()
{
    WorldDatabase::CreateInstance();
    return true;
}
