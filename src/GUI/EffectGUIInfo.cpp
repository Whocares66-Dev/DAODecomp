#include "EffectGUIInfo.h"
#include "CGameEffect.h"

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x006A4360
void EffectGUIInfo::SyncFromEffect(void *effect)
{
    CGameEffect *e = (CGameEffect *)effect;
    a58.Set(e->abilityId);
    if (e->duration == 0)
    {
        a68.Set(0.0f);
    }
    else
    {
        a68.Set((float)(e->duration - e->elapsed) / (float)e->duration);
    }
    a78.Set(e->duration - e->elapsed);
    a88.Set(e->ConsidersHostile());
}

// FUNCTION: 0x006A99F0
EffectGUIInfo::EffectGUIInfo() : a58(0u), a68(0.0f), a78(0), a88(false)
{
    RegisterMember(this, L"AbilityID", &a58);
    RegisterMember(this, L"RemainingPercent", &a68);
    RegisterMember(this, L"RemainingTime", &a78);
    RegisterMember(this, L"IsConsideredHostile", &a88);
}

// From src/GUI/0x006A9C60_EffectGUIInfo_EffectGUIInfo.cpp
// FUNCTION: 0x006A9C60
EffectGUIInfo::~EffectGUIInfo()
{
}
