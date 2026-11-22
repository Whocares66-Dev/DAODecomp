// Candidate for 0x0070D490 GameModeExplore::TeleportPlayerToCursor.

#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

class Hit {
public:
    float x;
    float y;
    float z;
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCArea {
public:
};



class SyncAlign {
public:
    void SetRate(float rate);
    void StopPartnerRate();
};

class CCObject {
public:
    CCArea* Area();
    void ReplayEffectAnimation(unsigned char playPause);
    void SetPosition(void* position, bool force);
    unsigned char QueueJumpToLocation(void* position, int area, unsigned char flag, int a4, int a5);
};

class CClientExoApp {
public:
    void* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

// keeps its own GameModeExplore: C2440 'initializing' : cannot convert from 'void *' to 'Hit *'
class GameModeExplore {
public:
    void TeleportPlayerToCursor();
    char pad0[0xD0];
    Hit* cursorHit;
    bool groundWalkable;
};

// FUNCTION: 0x0070D490
void GameModeExplore::TeleportPlayerToCursor()
{
    if (!groundWalkable)
        return;
    Hit* hit = cursorHit;
    if (!hit)
        return;
    Vec3f pos;
    pos.x = hit->x;
    pos.y = hit->y;
    pos.z = hit->z;
    CCObject* obj = (CCObject*)g_clientExoApp->GetControlledCreature();
    if (!obj)
        return;
    CCArea* area = obj->Area();
    if (!area)
        return;
    ((EffectsHolder*)((char*)obj + 0x70))->RemoveSyncEffects();
    SyncAlign* sync = (SyncAlign*)((char*)obj + 0x744);
    sync->SetRate(0.0f);
    sync->StopPartnerRate();
    obj->ReplayEffectAnimation(1);
    obj->SetPosition(&pos, false);
    SmartData::Attribute* attr = (SmartData::Attribute*)((char*)area + 4);
    obj->QueueJumpToLocation(&pos, attr->Get(), 0, 0, 0);
}
