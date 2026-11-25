#include "CCCreature.h"
#include "CCArea.h"
#include "PartyFollow.h"
#include "SmartData/Attribute.h"
#include <math.h>
#include <xmmintrin.h>






struct Vec3f {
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
