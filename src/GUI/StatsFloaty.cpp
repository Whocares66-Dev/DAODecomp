#include "StatsFloaty.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCObject.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "TlkString.h"

static __forceinline float PropTotal(CCCreatureStats *st, unsigned int id)
{
    CreatureProperties &p = st->properties;
    if (id < 1000 && id < p.InlineSize() && p[id])
        return (*p.GetProperty(id))->GetTotal();
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.InlineSize() &&
             *static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))
        return (*static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))->GetTotal();
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             CreatureProperties::s_partyProperties[id - 2000])
        return (*static_cast<CreatureProperties *>(&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))
            ->GetTotal();
    return 0.0f;
}

static __forceinline float PropCurrent(CCCreatureStats *st, unsigned int id)
{
    CreatureProperties &p = st->properties;
    if (id < 1000 && id < p.InlineSize() && p[id])
        return (*p.GetProperty(id))->GetCurrent();
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.InlineSize() &&
             *static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))
        return (*static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             CreatureProperties::s_partyProperties[id - 2000])
        return (*static_cast<CreatureProperties *>(&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))
            ->GetCurrent();
    return 0.0f;
}

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateStatsIDs;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsFlags;
extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateStatsNames;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsCurrentHealths;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsTotalHealths;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsRanks;

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x00764E40
void StatsFloaty::Update(float dt)
{
    Floaty::Update(dt);
    ECBase::ECString name(*static_cast<CCObject *>(targetObject)->nameAttribute.GetValueAddress()->GetText());
    CCObject *object = static_cast<CCObject *>(targetObject);
    StatsSnapshot s = {1, 0, 0, 0};
    CCCreature *c = object->GetCreature();
    if (c)
    {
        s.currentHealth = (int)PropCurrent(c->stats.Get(), 7);
        s.totalHealth = (int)PropTotal(c->stats.Get(), 7);

        if (c->isHostile.Get() || c->isInParty.Get() || c->IsInCombat())
            s.flags = 3;
        s.flags += c->stats.Get()->ClassHasMana() ? 8 : 0;
        int partyBits = c->isInParty.Get() ? 0x40 : 0;
        partyBits += c->isDeadAttribute.Get() ? 0x10 : 0;
        int combined = (c->isHostile.Get() ? 0x20 : 0) + s.flags;
        s.flags = combined + partyBits;
        s.rank = c->rank.Get();
    }
    if (name.size() == 0)
        name = *static_cast<CCObject *>(targetObject)->tagAttribute.Get();
    union {
        int whole;
        unsigned char byte;
    } same;
    same.whole = s.flags == lastStats.flags && s.currentHealth == lastStats.currentHealth &&
                 s.totalHealth == lastStats.totalHealth && s.rank == lastStats.rank;
    bool different = !same.byte;
    if (different)
    {
        lastStats.flags = s.flags;
        lastStats.currentHealth = s.currentHealth;
        lastStats.totalHealth = s.totalHealth;
        lastStats.rank = s.rank;
        g_floatyBatchUpdateStatsIDs.push_back(floatyId);
        g_floatyBatchUpdateStatsFlags.push_back(s.flags);
        g_floatyBatchUpdateStatsNames.push_back(name);
        g_floatyBatchUpdateStatsCurrentHealths.push_back(+s.currentHealth);
        g_floatyBatchUpdateStatsTotalHealths.push_back(+s.totalHealth);
        g_floatyBatchUpdateStatsRanks.push_back(+s.rank);
    }
}
