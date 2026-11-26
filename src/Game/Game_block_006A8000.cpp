#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static void Normalized(Vector3* out, const Vector3* v);
    static float Dot3(const float* a, const float* b);
};

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual bool IsActive();
};

struct MeleeRing {
    float x, y, z;
    int unkC;
    float radius;
};

class CCCreature;

class MeleeRings {
public:
    int pad[4];
    MeleeRing* NearestUsableRing(Math::Vector4f* p);
};

class CCObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual CCCreature* vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual float PersonalSpace();

    char pad0[0x70 - 0x10];  // data starts at +0x10: a 16-aligned class pads after its vfptr
    SEffectsHolder effects;   // 0x070
    char pad1[0x120 - 0x74];
    Math::Vector4f pos;       // 0x120
};

struct CCCombatData {
    int unk0;
    unsigned int attackTargetId;  // +4
};

class CCCreature : public CCObject {
public:
    bool IsInCombat();
    int HasRangedWeapon();
    char pad2[0xB28 - 0x130];
    unsigned char hasMoveTarget;  // 0xB28
    char pad3[0xB44 - 0xB29];
    MeleeRings meleeRings;        // 0xB44
    char pad4[0xC60 - 0xB54];
    CCCombatData* combatData;     // 0xC60

    bool IsWithinCombatApproachRange(unsigned int* outId, const Math::Vector4f* tpos, bool checkFacing);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Core {
public:
    void* first;
    void* last;
};

class CCItem {
public:
    int pad0[0x6F0 / 4];
    Core reservations;
    int GetReservationCount();
};

namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification { virtual ~ObserverNotification(); int pad[13]; };

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};



class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class CCreatureAttribute : public SmartData::SmartObject {
public:
    virtual ~CCreatureAttribute();
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> base;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> current;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> modifier;
};

// From src/Game/0x006A8380_CCCreature_IsWithinCombatApproachRange.cpp
// FUNCTION: 0x006A8380
bool CCCreature::IsWithinCombatApproachRange(unsigned int* outId, const Math::Vector4f* tpos, bool checkFacing)
{
    static float s_combatApproachSlack = 1.5f;
    static volatile float s_combatApproachRangeExtra = 0.25f;
    bool result = false;
    if (IsInCombat())
    {
        unsigned int id = combatData->attackTargetId;
        CCObject* target = g_clientExoApp->GetObjectById(id);
        if (target != 0)
        {
            if (target->effects.IsActive())
            {
                Vector3 tp;
                Vector3 diff;
                tp.x = target->pos.x;
                tp.y = target->pos.y;
                tp.z = target->pos.z;
                float extra;
                float radius = target->PersonalSpace();
                CCCreature* ct = target->vf10();
                if (ct != 0)
                {
                    MeleeRing* ring = ct->meleeRings.NearestUsableRing(&this->pos);
                    if (ring != 0)
                    {
                        diff.x = ring->x;
                        diff.y = ring->y;
                        diff.z = ring->z;
                        radius = ring->radius;
                        *(__m128*)&tp = *(__m128*)&diff;
                    }
                }
                if (!HasRangedWeapon())
                {
                    extra = s_combatApproachSlack;
                    if (hasMoveTarget != 0)
                        extra = s_combatApproachRangeExtra + extra;
                    radius = extra + radius + PersonalSpace();
                    radius = radius * radius;
                    float d = Math::Vector4f::DistanceSquared((Math::Vector4f*)&tp, &this->pos);
                    if (d < radius)
                    {
                        d = Math::Vector4f::DistanceSquared((Math::Vector4f*)&tp, tpos);
                        if (d < radius)
                        {
                            result = true;
                            if (checkFacing)
                            {
                                Vector3 a;
                                *(__m128*)&diff = _mm_sub_ps(*(__m128*)static_cast<const Math::Vector4f* volatile&>(tpos), *(__m128*)&this->pos);
                                Vector3::Normalized(&a, &diff);
                                __m128 origin = _mm_load_ps(&this->pos.x);
                                __m128 current = _mm_load_ps(&tp.x);
                                _ReadBarrier();
                                _mm_store_ps(&diff.x, _mm_sub_ps(current, origin));
                                Vector3::Normalized(&tp, &diff);
                                float dot = Vector3::Dot3(&a.x, &tp.x);
                                if (dot < 0.0f)
                                    result = false;
                            }
                            if (result) *outId = *(volatile unsigned int*)&id;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// From src/Game/0x006A9600_CCItem_GetReservationCount.cpp
// FUNCTION: 0x006A9600
int CCItem::GetReservationCount()
{
    unsigned int* p = (unsigned int*)reservations.first;
    if (p == 0)
        return 0;
    return ((int)reservations.last - (int)p) >> 2;
}

// From src/Game/0x006A9930_CCreatureAttribute_CCreatureAttribute.cpp
// FUNCTION: 0x006A9930
CCreatureAttribute::~CCreatureAttribute()
{
}
