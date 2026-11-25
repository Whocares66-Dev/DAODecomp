#include "CCArea.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A0D40 CCCreature::ReleaseAreaSlot.






// FUNCTION: 0x006A0D40
void CCCreature::ReleaseAreaSlot()
{
    if (pooledVfxHandle != -1)
    {
        if (GetArea() != 0)
        {
            // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns this)
            CCArea* area = (CCArea*)static_cast<CGameObject*>(GetArea())->vf08();
            if (area != 0)
            {
                int key = CGameObject_data.Get();
                area->StopVfxByKey(key);
            }
        }
        pooledVfxHandle = -1;
    }
}
