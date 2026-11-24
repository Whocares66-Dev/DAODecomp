#include <math.h>
#include <xmmintrin.h>

#include "MovementPath.h"

class CCParty {
public:
    char pad0[0x450];
    char formationSide;
};

class CCCreature;
class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern int g_debugPartyFollowFormation;

namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
};

class CCArea {
public:
    void NearestFree(float* a, float* b, float radius, MovementPath* path, int snap, float* out);
    int GetSafeLocation(float* position, float maxRadius, MovementPath* path, int reachable, float* out, bool snap, int creatureCheck, float minRadius);
};

class CCCreature {
public:
    virtual void vf00() {} virtual void vf04() {} virtual void vf08() {} virtual void vf0c() {}
    virtual void vf10() {} virtual void vf14() {} virtual void vf18() {} virtual void vf1c() {}
    virtual void vf20() {} virtual void vf24() {} virtual void vf28() {} virtual void vf2c() {}
    virtual void vf30() {} virtual void vf34() {} virtual void vf38() {} virtual void vf3c() {}
    virtual void vf40() {} virtual void vf44() {} virtual void vf48() {} virtual void vf4c() {}
    virtual void vf50() {} virtual void vf54() {} virtual void vf58() {} virtual void vf5c() {}
    virtual void vf60() {} virtual void vf64() {} virtual void vf68() {} virtual void vf6c() {}
    virtual void vf70() {} virtual void vf74() {} virtual void vf78() {} virtual void vf7c() {}
    virtual void vf80() {} virtual void vf84() {} virtual void vf88() {} virtual void vf8c() {}
    virtual void vf90() {} virtual void vf94() {} virtual void vf98() {}
    virtual double PersonalSpace();
    MovementPath* Movement();
    char pad0[0x254 - 4];
    int unk254;
    __forceinline int GetAreaId() const { return unk254; }
};

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
};

__forceinline __m128 SubtractVector(__m128 left, __m128 right) { return _mm_sub_ps(left, right); }

class PartyFollow {
public:
    Vector4f SlotOffsetLocation(const Vector4f& leaderPos, const Vector4f& leaderDir);
    static void __cdecl SlotLocation(unsigned int objectId, float* leaderPos, float* leaderDir, int slot, CCCreature* follower, CCArea* movement, float* out, char arrival);
    static float s_walkFormation[11][4];
    static float s_arrivalFormation[11][4];
    static float s_formationTight1[11][4];
    static float s_formationTight2[11][4];
    static float s_formationTight3[11][4];
};

// FUNCTION: 0x007605B0
void __cdecl PartyFollow::SlotLocation(unsigned int objectId, float* leaderPos, float* leaderDir, int slot, CCCreature* follower, CCArea* movement, float* out, char arrival)
{
    CCParty* party = g_clientExoApp->GetParty();
    CCArea* area = (CCArea*)movement;
    float* pOut = out;
    if (party->formationSide == 0) {
        if (slot == 0) {
            slot = 1;
        } else if (slot == 1) {
            slot = 0;
        } else if (slot > 2) {
            if ((slot & 1) != 0) {
                slot = slot + 1;
            } else {
                slot = slot - 1;
            }
        }
    }
    float* p;
    if (arrival == 0) {
        switch (g_debugPartyFollowFormation) {
        case 1:
            *(Pathfinding::Vector4f*)out = ((PartyFollow*)s_formationTight1[slot])->SlotOffsetLocation(*(Vector4f*)leaderPos, *(Vector4f*)leaderDir);
            break;
        case 2:
            *(Pathfinding::Vector4f*)out = ((PartyFollow*)s_formationTight2[slot])->SlotOffsetLocation(*(Vector4f*)leaderPos, *(Vector4f*)leaderDir);
            break;
        case 3:
            *(Pathfinding::Vector4f*)out = ((PartyFollow*)s_formationTight3[slot])->SlotOffsetLocation(*(Vector4f*)leaderPos, *(Vector4f*)leaderDir);
            break;
        case 4:
            *(Pathfinding::Vector4f*)out = ((PartyFollow*)s_arrivalFormation[slot])->SlotOffsetLocation(*(Vector4f*)leaderPos, *(Vector4f*)leaderDir);
            break;
        default:
            *(Pathfinding::Vector4f*)out = ((PartyFollow*)s_walkFormation[slot])->SlotOffsetLocation(*(Vector4f*)leaderPos, *(Vector4f*)leaderDir);
            break;
        }
    } else {
        *(Pathfinding::Vector4f*)out = ((PartyFollow*)s_arrivalFormation[slot])->SlotOffsetLocation(*(Vector4f*)leaderPos, *(Vector4f*)leaderDir);
    }
    
    (void)0;
    if (movement != 0) {
        CCCreature* f = (CCCreature*)follower;
        MovementPath* path = f->Movement();
        if (!path->IsFree(out, f->GetAreaId(), 0, 0)) {
            Vec4f local60;
            Vec4f local50;
            local60.x = out[0];
            local60.y = out[1];
            local60.z = out[2];
            *(__m128*)&local50 = SubtractVector(*(__m128*)leaderPos, *(__m128*)out);
            ((CCArea*)movement)->NearestFree((float*)&local60, (float*)&local50, 2.0f, path, 0, out);
        }
        if (arrival != 0) {
            path->SetStart(((SmartData::Attribute*)((char*)movement + 4))->Get(), *(Vector4f*)out, *(Vector4f*)leaderDir);
            path->SetGoal(((SmartData::Attribute*)((char*)movement + 4))->Get(), (Vector4f*)leaderPos, (Vector4f*)leaderDir);
            path->parameters->moverId = ((SmartData::Attribute*)((char*)follower + 4))->Get();
            path->targetId = objectId;
            if (!path->Direct(1, 1)) {
                CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(objectId);
                float fd = 0.0f;
                if (c != 0) {
                    double a1 = c->PersonalSpace();
                    double a2 = f->PersonalSpace();
                    fd = (float)(a2 + a1);
                }
                ((CCArea*)movement)->GetSafeLocation(leaderPos, 5.0f, path, 1, out, false, 1, fd);
            }
        }
    }
}

