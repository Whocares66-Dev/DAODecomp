#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "GroupHostility.h"

extern CClientExoApp *g_clientExoApp;

// Not in CCCreature.cpp: here the perceived-set iterator pair is built by a
// call to its constructor (0x005389F0), while IsPerceivingHostiles 0x006AC230
// there expands the same constructor; one unit cannot do both (an explicit
// specialization after the implicit use is error C2908).
template <> std::pair<std::set<int>::const_iterator, bool>::pair();

// FUNCTION: 0x006B8470
void CCCreature::QueuePerceivedOfGroup(unsigned int group)
{
    {
        DefaultSet<int>::Iterator it;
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
