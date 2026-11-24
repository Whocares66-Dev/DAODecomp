#include "../../include/ProjectileCache/ProjectileEntry.h"

// From src/Game/0x007E68C0_ProjectileCache_ProjectileEntry_Load.cpp
// FUNCTION: 0x007E68C0
void ProjectileCache::ProjectileEntry::Load()
{
    C2DASource* t = g_rules->gdaStore->FindTable(4);
    if (t != 0) {
        t->GetStringByRowId(key, 0xfd8403d5, &modelName);
        t->GetFloatByRowId(key, 0xfd480c46, &acceleration);
        t->GetFloatByRowId(key, 0xdb26d384, &minSpeed);
        t->GetFloatByRowId(key, 0xfd919690, &topSpeed);
        t->GetFloatByRowId(key, 0x796e13b, &impactTimeout);
        t->GetBoolByRowId(key, 0x73e07c85, (unsigned char*)&staticCollisions);
        t->GetBoolByRowId(key, 0x97ca5911, (unsigned char*)&dynamicCollisions);
        t->GetBoolByRowId(key, 0xa2166177, (unsigned char*)&simulation);
        t->GetBoolByRowId(key, 0x7217a33b, (unsigned char*)&alphaFade);
    }
}

// From src/Game/0x007E8AB0_ProjectileCache_ProjectileEntry_ProjectileEntry.cpp
// FUNCTION: 0x007E8AB0
ProjectileCache::ProjectileEntry::ProjectileEntry()
{
    acceleration = 0.0f;
    staticCollisions = false;
    minSpeed = 0.0f;
    dynamicCollisions = false;
    topSpeed = 0.0f;
    simulation = false;
    impactTimeout = 0.0f;
    alphaFade = false;
}

namespace ProjectileCache {
class __declspec(novtable) ProjectileEntry;
}

// From src/Game/0x007E8BA0_ProjectileCache_ProjectileEntry_ProjectileEntry.cpp
// FUNCTION: 0x007E8BA0
ProjectileCache::ProjectileEntry::~ProjectileEntry()
{
}

