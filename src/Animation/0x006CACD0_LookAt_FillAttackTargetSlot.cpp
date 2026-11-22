// Candidate for 0x006CACD0 LookAt::FillAttackTargetSlot.
#include "LookAt/AimInfo.h"  // verified class header (tools/adopt.py)
namespace SmartData {
struct Attribute {
    int pad0[3];
    int unkC;
    int Get();
};
}

struct CombatData {
    int unk0;
    int attackTargetId;
};

namespace Math {
struct Vector4f { float x, y, z, w; };
}

struct CProjectile {
    char pad0[0x4a8];
    unsigned int targetHook;
    char pad1[0x4c0 - 0x4ac];
    unsigned int targetId;
    char pad2[0x4e0 - 0x4c4];
    Math::Vector4f destination;
};

void* operator_new(unsigned int size);

struct CCObject {
    char pad0[4];
    SmartData::Attribute field_0x4;
    char pad1[0x440 - 0x14];
    void* GetProjectileQueue();
};

struct CCCreature : CCObject {
    char pad440[0xc60 - 0x440];
    CombatData* combatData;
};

struct CClientExoApp {
    CProjectile* GetProjectileById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace std {
template<class T> struct list { T* front(); };
}

namespace LookAt {
struct Controller {
    CCCreature* owner;
    char pad0[0x14c - 4];
    int targetSlots[4];
    unsigned int FillAttackTargetSlot(AimInfo* aimInfo);
};

// FUNCTION: 0x006CACD0
unsigned int Controller::FillAttackTargetSlot(AimInfo* aimInfo)
{
    Math::Vector4f* buf;
    const CProjectile* p;
    targetSlots[0] = owner->combatData->attackTargetId;
    p = g_clientExoApp->GetProjectileById(*((std::list<unsigned int>*)owner->GetProjectileQueue())->front());
    if (p != 0) {
        if (p->targetId != 0xffffffffu) {
            unsigned int hook = p->targetHook;
            aimInfo->targetHook = hook;
            targetSlots[0] = p->targetId;
            return hook;
        }
        buf = (Math::Vector4f*)operator_new(0x10);
        if (buf != 0) {
            buf->x = p->destination.x;
            buf->y = p->destination.y;
            buf->z = p->destination.z;
        } else {
            buf = 0;
        }
        aimInfo->buffer = buf;
        return targetSlots[0] = owner->field_0x4.Get();
    }
    // The original falls through without a return value when no projectile is found.
}
} // namespace LookAt
