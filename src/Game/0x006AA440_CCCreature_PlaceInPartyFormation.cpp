// Candidate for 0x006AA440 CCCreature::PlaceInPartyFormation.

#include "CCParty.h"
#include "CCCreature.h"
#include "PartyFollow.h"
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"

// LTCG: the exe knows these two (0x0069F140, 0x006A7D30) leave ecx alone; their real bodies, visible and out of line,
// give the compiler the same knowledge.
__declspec(noinline) bool CCCreature::InPartyByte() { return unkC95; }
__declspec(noinline) bool CCCreature::IsControlled()
{
    int a = CGameObject_data.Get();
    if (a == g_clientExoApp->GetControlledCreatureId()) return true;
    return false;
}

// FUNCTION: 0x006AA440
bool CCCreature::PlaceInPartyFormation(CCCreature *controlled, float *arg)
{
    if (InPartyByte())
    {
        if (!IsControlled())
        {
            unsigned int a = controlled->CGameObject_data.Get();
            unsigned int b = CGameObject_data.Get();
            int slot = GetParty()->GetFollowerSlot(b, a);
            unsigned int c = controlled->CGameObject_data.Get();
            PartyFollow::SlotLocation(c, &controlled->position.x, &controlled->orientation.x,
                                      slot, this, GetArea(), arg, 1);
            return true;
        }
    }
    return false;
}
