#include "PartyFollow.h"
#include <math.h>
#include <xmmintrin.h>
#include "CCCreature.h"
#include "CCArea.h"
#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#pragma comment(linker, "/alternatename:_FUN_004EE570=?ToAngle@Vector3@@SAMABV1@@Z")

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
};

typedef void* (__thiscall *VirtFn)(void*);

extern CClientExoApp* g_clientExoApp;

extern "C" float __cdecl FUN_004EE570(const Vector3& v);


// From src/AI/0x00760460_PartyFollow_SetCatchUp.cpp
// FUNCTION: 0x00760460
void PartyFollow::SetCatchUp(void* leader, void* follower)
{
    char* f = (char*)follower;
    int* p = *(int**)(f + 0xc60);
    if (p == 0 || *p == 0) {
        Vec3f d;
        *(__m128*)&d = _mm_sub_ps(*(__m128*)((char*)leader + 0x120), *(__m128*)(f + 0x120));
        float sum = d.y * d.y + d.x * d.x + d.z * d.z;
        float dist = (float)sqrt(sum);
        if (dist > 2.0f) {
            if (IsObjectOnScreen(follower, 0, 0, 0) == 0) {
                float t = (float)((double)dist - 2.0);
                *(float*)(f + 0xb0c) = (float)((double)t / 2.5);
            }
        }
    }
}

// From src/AI/0x007607F0_PartyFollow_PartyFollow.cpp
// FUNCTION: 0x007607F0
PartyFollow::PartyFollow()
{
    for (unsigned int slot = 0; slot < 11; ++slot)
        slotLength[slot] = GetSlotLength(slot);
}

// From src/AI/0x00760810_PartyFollow_WouldBeLocation.cpp
// FUNCTION: 0x00760810
float* PartyFollow::WouldBeLocation(float* out, void* follower, void* leader, unsigned int slot, int arrival)
{
    out[0] = *(float*)((char*)leader + 0x120);
    out[1] = *(float*)((char*)leader + 0x124);
    out[2] = *(float*)((char*)leader + 0x128);
    if (slot <= 10) {
        Vec4f dir;
        Vec4f pos;
        *(__m128*)&dir = *(__m128*)((char*)leader + 0xab0);
        pos.x = *(float*)((char*)leader + 0x120);
        pos.y = *(float*)((char*)leader + 0x124);
        pos.z = *(float*)((char*)leader + 0x128);
        float sum = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        float len = (float)sqrt(sum);
        static const double s_minUnitDirectionLength = 0.99;
        if (len < s_minUnitDirectionLength) {
            *(__m128*)&dir = *(__m128*)((char*)leader + 0x130);
        }
        unsigned int objectId = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)leader + 4))->Get();
        PartyFollow::SlotLocation(objectId, (float*)&pos, (float*)&dir, slot, (CCCreature *)(follower), (CCArea *)(((VirtFn*)(*(void**)follower))[40](follower)), out, arrival);
        return out;
    }
    ((CCArea*)((VirtFn*)(*(void**)leader))[40](leader))->GetSafeLocation((const Math::Vector4f *)(out), 4.0f, ((CCCreature*)follower)->Movement(), 1, (Math::Vector4f *)(out), false, 1, 0.0f);
    return out;
}

// From src/AI/0x00760C60_PartyFollow_ResetCatchUp.cpp
// FUNCTION: 0x00760C60
void __stdcall PartyFollow::ResetCatchUp(CCParty* party)
{
    ECBase::ECDynArray<unsigned int> a(0);
    a = party->activePartyIds;
    ECBase::ECDynArray<unsigned int> b(0);
    b = party->nonPartyFollowerIds;

    unsigned n = a.size();
    unsigned total = n + b.size();
    for (unsigned i = 0; i < total; ++i) {
        CCCreature* c;
        if (i < n) c = g_clientExoApp->GetCreatureById(a[i]);
        else c = g_clientExoApp->GetCreatureById(b[i-n]);
        if (c) c->movementController.speedOffset = 0.0f;
    }
}

// From src/AI/0x00A38A40_PartyFollow_SlotOffsetLocation.cpp
// FUNCTION: 0x00A38A40
float* PartyFollow::SlotOffsetLocation(float* out, float* leaderPos, float* leaderDir)
{
    out[0] = leaderPos[0];
    out[1] = leaderPos[1];
    out[2] = leaderPos[2];
    Vec4f rot;
    Vec4f nrm;
    Vec4f buf;
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    Quaternion::RotateVector((Vector3*)&rot, Quaternion::FromYawPitchRoll((Quaternion*)&buf, FUN_004EE570(*(const Vector3*)leaderDir), 0.0f, 0.0f), Vector3::Normalized((Vector3*)&nrm, (Vector3*)&buf));
    buf.x = slotLength[0];
    buf.y = slotLength[1];
    buf.z = slotLength[2];
    float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
    float len = (float)sqrt(sum);
    __m128 o = *(__m128*)out;
    buf.x = rot.x * len;
    buf.y = rot.y * len;
    buf.z = rot.z * len;
    *(__m128*)out = _mm_add_ps(o, *(__m128*)&buf);
    return out;
}
