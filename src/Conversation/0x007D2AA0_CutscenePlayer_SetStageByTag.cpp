#include <windows.h>
#include <xmmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[5];
    int size;
    int pad1;
};
}

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    void* CopyXYZ(void* src);
    static Vector3* Normalized(Vector3* out, const Vector3* v);
    static float ToAngle(const Vector3& v);
};

__declspec(align(16)) struct Quaternion {
    float x, y, z, w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
};

class CCArea {
public:
    void* FindNearestNamedEntry(void* name, float* position);
};

class CCObject {
public:
    char pad0[0x120];
    Vector3 position;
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

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern int DAT_00AF046C;

class Resources {
public:
    int unk0;
    Resources& operator=(const Resources& other);
    ~Resources();
    void* Data();
    int Size();
    static Resources Find(void* name, int n);
};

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
        struct { Vector3 up; float pad0, pad1, pad2; float angle; float x, y, z, w; } facing;
        Vector3& up = facing.up;
        Vector3& dir = *(Vector3*)&facing.x;
        struct { Vector3 pos; Quaternion q; } placement;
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
        if (field0xc0.unk0 != 0) {
            unsigned int sz = field0xc0.Size();
            stageData = field0xc0.Data();
            stageSize = sz;
        }
        return true;
    }
    return false;
}



