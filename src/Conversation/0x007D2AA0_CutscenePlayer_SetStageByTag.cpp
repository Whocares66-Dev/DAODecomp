#include <windows.h>
#include <xmmintrin.h>
#define NormalizedOrXAxis(out, in) NormalizedOrXAxis(out, in); void* CopyXYZ(void* src); static float ToAngle(const Vector3& v)
#include "Quaternion.h"
#undef NormalizedOrXAxis
class CCParty;
class CCCreature;
#define GetGameMode() GetGameMode(); CCParty* GetParty(); CCCreature* GetCreatureById(unsigned int id)
#include "Resources.h"
#undef GetGameMode
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class CCArea {
public:
    void* FindNearestNamedEntry(void* name, float* position);
};

class CCObject {
public:
    char pad0[0x120];
    __declspec(align(16)) Vector3 position;
    float positionW;
    CCArea* Area();
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int pad0;
};
}

class CCParty {
public:
    char pad0[0x1e8];
    SmartData::Attribute leader;
};

class CCCreature : public CCObject {};

extern int DAT_00AF046C;

class CutscenePlayer {
public:
    char pad0[0x48];
    std::wstring stageResRef;
    char pad1[0xc0 - 0x48 - sizeof(std::wstring)];
    Resources field0xc0;
    void* stageData;
    unsigned int stageSize;
    char pad2[0x11d - 0xcc];
    bool stageAtCurrentLocation;
    char pad3[0x120 - 0x11e];
    unsigned int stageSpeakerId;

    void SetStage(void* position, void* orientation);
    bool SetStageByTag(void* stageName);
};

// FUNCTION: 0x007D2AA0
bool CutscenePlayer::SetStageByTag(void* stageName)
{
    if (g_clientExoApp != 0 && stageResRef.size != 0 && *(int*)((char*)stageName + 0x14) != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        unsigned int leaderId = party->leader.Get();
        CCCreature* __restrict creature = g_clientExoApp->GetCreatureById(leaderId);
        CCArea* area = creature->Area();
        __declspec(align(16)) struct { Vector3 up; float upW; float pad0, pad1, pad2; float angle; float x, y, z, w; } facing;
        Vector3& up = facing.up;
        Vector3& dir = *(Vector3*)&facing.x;
        __declspec(align(16)) struct { Vector3 pos; float posW; Quaternion q; } placement;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        if (stageAtCurrentLocation) {
            CCCreature* __restrict spk = g_clientExoApp->GetCreatureById(stageSpeakerId);
            if (spk == 0) return false;
            *(__m128*)&placement.pos = *(__m128*)&spk->position;
            *(__m128*)&up = _mm_sub_ps(*(__m128*)&creature->position, *(__m128*)&placement.pos);
            *(__m128*)&dir = *(__m128*)Vector3::Normalized((Vector3*)&placement.q, &up);
        } else {
            char* entry = (char*)area->FindNearestNamedEntry(stageName, &creature->position.x);
            if (*(int*)(entry + 0x48) == 0) return false;
            
            placement.pos.CopyXYZ(entry);
            __m128 entryPosition = *(__m128*)&placement.pos;
            _ReadWriteBarrier();
            *(__m128*)&placement.pos = entryPosition;
            up.CopyXYZ(entry + 0xc);
            *(__m128*)&dir = *(__m128*)&up;
        }
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        facing.angle = Vector3::ToAngle(dir);
        facing.angle = facing.angle * 0.017453279346227646;
        Quaternion* orientation = placement.q.FromAxisAngle(&up.x, facing.angle);
        SetStage(&placement.pos, orientation);
        field0xc0 = Resources::Find(&stageResRef, DAT_00AF046C);
        if (field0xc0.resource != 0) {
            unsigned int sz = field0xc0.Size();
            stageData = field0xc0.Data();
            stageSize = sz;
        }
        return true;
    }
    return false;
}



