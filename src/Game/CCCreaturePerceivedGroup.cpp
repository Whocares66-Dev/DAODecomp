#include "PCH/GamePCH.h"
#include <intrin.h>
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCArea.h"
#include "GroupHostility.h"

extern CClientExoApp *g_clientExoApp;

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

// Not in CCCreature.cpp: here the perceived-set iterator pair is built by a
// call to its constructor (0x005389F0), while IsPerceivingHostiles 0x006AC230
// there expands the same constructor; one unit cannot do both (an explicit
// specialization after the implicit use is error C2908).
template __declspec(noinline) std::pair<std::multiset<unsigned long>::const_iterator, bool>::pair();

static __forceinline bool PerceivedSetContains(DefaultSet<unsigned long> &seen, const unsigned long &id)
{
    return seen.Contains(&id);
}

// FUNCTION: 0x006B8250
void CCCreature::OnGroupChanged(unsigned int oldGroup, unsigned int newGroup)
{
    ECBase::ECDynArray<unsigned int> &myPending = pendingHostilityChanged;
    unsigned int myGroup = groupId;
    CCParty *party = g_clientExoApp->GetParty();
    bool hostile = g_clientExoApp->groupHostility->ForScript_GetGroupHostility(party->joinGroupId, myGroup) == 1;
    isHostile.Set(hostile);

    DefaultSet<unsigned long>::Iterator iterator;
    unsigned int id = perceivedIds.Begin(iterator);
    GroupHostility *hostility = g_clientExoApp->groupHostility;
    while (iterator.second)
    {
        _ReadWriteBarrier();
        CCCreature *perceived = g_clientExoApp->GetCreatureById(id);
        if (perceived != 0)
        {
            unsigned int group = perceived->groupId;
            int oldHostility = hostility->ForScript_GetGroupHostility(oldGroup, group);
            group = perceived->groupId;
            int newHostility = hostility->ForScript_GetGroupHostility(newGroup, group);
            if (oldHostility != newHostility)
            {
                myPending.push_back(perceived->CGameObject_data.Get());
            }
        }
        id = perceivedIds.Next(iterator);
    }

    CCArea *area = GetArea();
    if (area != 0)
    {
        ECBase::ECDynArray<unsigned int> &creatures = area->creatures;
        for (unsigned int i = 0; i < creatures.size(); ++i)
        {
            CCCreature *observer = g_clientExoApp->GetCreatureById(creatures[i]);
            if (observer != 0 &&
                PerceivedSetContains(observer->perceivedIds, static_cast<unsigned long>(CGameObject_data.Get())))
            {
                unsigned int group = observer->groupId;
                int oldHostility = hostility->ForScript_GetGroupHostility(group, oldGroup);
                group = observer->groupId;
                int newHostility = hostility->ForScript_GetGroupHostility(group, newGroup);
                if (oldHostility != newHostility)
                {
                    unsigned int myId = CGameObject_data.Get();
                    observer->pendingHostilityChanged.push_back(myId);
                }
            }
        }
    }
}

// FUNCTION: 0x006B8470
void CCCreature::QueuePerceivedOfGroup(unsigned int group)
{
    {
        DefaultSet<unsigned long>::Iterator it;
        int id = perceivedIds.Begin(it);
        while (it.second)
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(id);
            if (c != 0 && c->groupId == group)
            {
                pendingHostilityChanged.push_back(c->CGameObject_data.Get());
            }
            id = perceivedIds.Next(it);
        }
    }
    if (GetParty()->joinGroupId == group)
    {
        bool hostile = g_clientExoApp->groupHostility->IsCreatureHostileToGroup(group, this) == 1;
        isHostile.Set(hostile);
    }
}
