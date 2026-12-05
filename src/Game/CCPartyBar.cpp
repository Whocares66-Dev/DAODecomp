#include "PCH/GamePCH.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CClientExoApp.h"

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x00635B60
void CCParty::RebuildBar()
{
    int used = 0;
    int alive = 0;
    int selectedTotal = 0;
    ECBase::ECDynArray<unsigned int> ids(4), summonIds(4);
    ECBase::ECDynArray<SmartData::Attribute<bool> > flags(4), summonFlags(4);
    for (unsigned int i = 0; i < 4; ++i)
    {
        ids[i] = ~0u;
        summonIds[i] = ~0u;
        flags[i].Set(false);
        summonFlags[i].Set(false);
    }
    unsigned int count = activePartyIds.InlineSize();
    for (unsigned int i = 0; i < count && used < 4; ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (creature)
        {
            alive += (static_cast<unsigned char>(creature->IsPickable()) && !creature->IsDead()) ? 1 : 0;
            if (!creature->isSummonedCreature.Get())
            {
                ids[used] = activePartyIds[i];
                summonIds[used] = creature->summonedCreatureId.Get();
                flags[used].Set(selectedIds.VectorContains((*members.GetValueAddress())[used]));
                summonFlags[used].Set(selectedIds.VectorContains(creature->summonedCreatureId.Get()));
                selectedTotal += (flags[used].Get() ? 1 : 0) + (summonFlags[used].Get() ? 1 : 0);
                ++used;
            }
        }
    }
    members.Set(ids);
    summons.Set(summonIds);
    memberSelected.Set(flags);
    summonSelected.Set(summonFlags);
    selectableMemberCount.Set(alive);
    selectedCount.Set(selectedTotal);
}
