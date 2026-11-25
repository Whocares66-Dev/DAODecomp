#include "CCArea.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A0CE0 CCCreature::ReserveAreaSlot.





// FUNCTION: 0x006A0CE0
void CCCreature::ReserveAreaSlot(Math::Vector4f* a, const Vector3& b)
{
    if (GetArea() != 0)
    {
        // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns this)
        CCArea* area = (CCArea*)static_cast<CGameObject*>(GetArea())->vf08();
        if (area != 0)
        {
            unsigned int v = area->PlacePooledVfx(CGameObject_data.Get(), (void*)a, (void*)&b);
            pooledVfxHandle = v;
        }
    }
}
