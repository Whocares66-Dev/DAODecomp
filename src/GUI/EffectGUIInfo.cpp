// The original translation unit of the object 0x006A4360..0x006A4440 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

#include "CWalkHitInfo.h"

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

// From src/Physics/0x006A43F0_CWalkHitInfo_CWalkHitInfo.cpp
// FUNCTION: 0x006A43F0
CWalkHitInfo::CWalkHitInfo()
{
    unk40 = 0;
    unk44 = 0;
}
