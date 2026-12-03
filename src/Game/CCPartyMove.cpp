#include "CCParty.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "PartyFollow.h"

template __declspec(noinline) void std::vector<CCCreature *>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<CCCreature *>::~ECDynArray()
{
}

static __forceinline float Distance2DSq(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f d;
    d.v = _mm_sub_ps(a.v, b.v);
    float z = 0.0f;
    return d.x * d.x + d.y * d.y + z * z;
}

// FUNCTION: 0x006389F0
void CCParty::MoveGroupTo(float *point, bool run)
{
    ECBase::ECDynArray<CCCreature *> selection(0);
    GetSelectionFiltered(0x81, &selection);
    if (!selection.RawFirst() || !selection.size())
        return;

    CCCreature *__restrict leader = g_clientExoApp->GetControlledCreature();
    leader->MoveToLocation(reinterpret_cast<Math::Vector4f *>(point), run, 0.0f, 1, 0);

    Math::Vector4f direction;
    direction.v = _mm_sub_ps(_mm_load_ps(point), leader->position.v);
    if (direction.x == 0.0f && direction.y == 0.0f && direction.z == 0.0f)
    {
        direction.v = leader->orientation.v;
    }
    else
    {
        Math::Vector4f tmp;
        direction.v = Vector3::Normalized(&tmp, &direction)->v;
    }

    float dot =
        leader->orientation.y * direction.y + leader->orientation.x * direction.x + leader->orientation.z * direction.z;
    if (dot < 0.0f)
        g_clientExoApp->GetParty()->FlipFormationSide();

    unsigned int leaderId = leader->CGameObject_data.Get();
    int count = selection.size();
    float leaderDist = Distance2DSq(leader->position, *reinterpret_cast<const Math::Vector4f *>(point));
    float lastDist = Distance2DSq(selection[count - 1]->position, *reinterpret_cast<const Math::Vector4f *>(point));
    int delay = (lastDist < leaderDist) ? 300 : 0;

    bool inCombat = leader->IsInCombat();
    for (int i = 0; i < count; ++i)
    {
        CCCreature *creature = selection[i];
        if (creature->CGameObject_data.Get() == leaderId)
            continue;
        Math::Vector4f destination(0.0f, 0.0f, 0.0f);
        unsigned int followerId = creature->CGameObject_data.Get();
        int slot = GetFollowerSlot(followerId, leaderId);
        PartyFollow::SlotLocation(leaderId, point, &direction.x, slot, creature, creature->GetArea(), &destination.x,
                                  0);
        int order = slot + 1 < count ? slot + 1 : count;
        int wait = order * 300 + delay;
        if (inCombat)
            wait /= 5;
        creature->MoveToLocation(&destination, run, 0.0f, 1, wait);
    }
}
