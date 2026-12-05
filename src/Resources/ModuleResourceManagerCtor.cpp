#include "PCH/ResourcesPCH.h"
#include "ModuleResourceManager.h"

// FUNCTION: 0x005DB6E0
ModuleResourceManager::ModuleResourceManager() : packageNames(0)
{
    currentTree = 0;
    resourcesLoaded = false;
    rulesLoaded = false;
}

// FUNCTION: 0x005DB760 ModuleResourceManager::~ModuleResourceManager
void ModuleResourceManager_EmitDestructor(ModuleResourceManager *p)
{
    p->ModuleResourceManager::~ModuleResourceManager();
}
