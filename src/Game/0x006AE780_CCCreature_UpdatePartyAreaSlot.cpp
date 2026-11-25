#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006AE780 CCCreature::UpdatePartyAreaSlot.






// FUNCTION: 0x006AE780
void CCCreature::UpdatePartyAreaSlot()
{
    CCParty* party = g_clientExoApp->GetParty();
    bool inParty = g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get()) == 1;
    bool selected = inParty && party->IsSelected(CGameObject_data.Get());
    struct Locals { Math::Vector4f pos; Vector3 zero; };
    __declspec(align(16)) Locals loc;
    Math::Vector4f& pos = loc.pos;
    Vector3& zero = loc.zero;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (!inParty || !selected || IsDead() || !GetMoveToLocationTarget(&pos))
    {
        if (pooledVfxHandle != -1)
        {
            ReleaseAreaSlot();
        }
        return;
    }
    if (pooledVfxHandle != -1)
    {
        if (Vector3::NotEquals((const Vector3*)&areaSlotPosition, (const Vector3*)&pos))
        {
            ReleaseAreaSlot();
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            ReserveAreaSlot(&pos, zero);
            goto store;
        }
        if (pooledVfxHandle != -1)
        {
            goto store;
        }
    }
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    ReserveAreaSlot(&pos, zero);
store:
    areaSlotPosition.v = pos.v;
}
