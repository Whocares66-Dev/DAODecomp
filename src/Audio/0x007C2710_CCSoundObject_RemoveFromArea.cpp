#include "CCArea.h"
#include "CCSoundObject.h"
// Candidate for 0x007C2710 CCSoundObject::RemoveFromArea.

// FUNCTION: 0x007C2710
void CCSoundObject::RemoveFromArea()
{
    CCArea* area = GetArea();
    if (area != 0) {
        unsigned int id = CGameObject_data.Get();
        area->RemoveObject(id);
    }
    areaId = -1;
}
