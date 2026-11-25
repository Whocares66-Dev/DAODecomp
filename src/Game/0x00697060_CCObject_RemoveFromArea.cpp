#include "SmartData/Attribute.h"
#include "CCObject.h"
// Candidate for 0x00697060 CCObject::RemoveFromArea.



#include "CCArea.h"



// FUNCTION: 0x00697060
void CCObject::RemoveFromArea()
{
    CCArea* area = Area();
    if (area != 0) {
        areaId = -1;
        area->RemoveObjectFromTeam(this, teamId);
        unsigned int id = CGameObject_data.Get();
        area->RemoveObject(id);
        ResetVisualState();
        UpdateAILevel();
    }
}
