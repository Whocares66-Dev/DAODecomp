#include "EffectGUIInfo.h"
#include "CGameEffect.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

#define DAO_VDUMMY_21 \
    virtual void vf00() {} virtual void vf01() {} virtual void vf02() {} virtual void vf03() {} \
    virtual void vf04() {} virtual void vf05() {} virtual void vf06() {} virtual void vf07() {} \
    virtual void vf08() {} virtual void vf09() {} virtual void vf0A() {} virtual void vf0B() {} \
    virtual void vf0C() {} virtual void vf0D() {} virtual void vf0E() {} virtual void vf0F() {} \
    virtual void vf10() {} virtual void vf11() {} virtual void vf12() {} virtual void vf13() {} \
    virtual void vf14() {}

struct AttrInt {
    DAO_VDUMMY_21
    virtual void Set(int v);
    int pad[3];
};

struct AttrFloat {
    DAO_VDUMMY_21
    virtual void Set(float v);
    int pad[3];
};

struct AttrBool {
    DAO_VDUMMY_21
    virtual void Set(bool v);
    int pad[3];
};

static __forceinline float RemainingFraction(CGameEffect* e)
{
    if (e->duration == 0)
        return 0.0f;
    return (float)(e->duration - e->elapsed) / (float)e->duration;
}


// From src/GUI/0x006A4360_EffectGUIInfo_SyncFromEffect.cpp
// FUNCTION: 0x006A4360
void EffectGUIInfo::SyncFromEffect(void* effect)
{
    CGameEffect* e = (CGameEffect*)effect;
    a58.Set(e->abilityId);
    if (e->duration == 0) {
        a68.Set(0.0f);
    } else {
        a68.Set((float)(e->duration - e->elapsed) / (float)e->duration);
    }
    a78.Set(e->duration - e->elapsed);
    a88.Set(e->ConsidersHostile());
}

// From src/GUI/0x006A9C60_EffectGUIInfo_EffectGUIInfo.cpp
// FUNCTION: 0x006A9C60
EffectGUIInfo::~EffectGUIInfo()
{
}
