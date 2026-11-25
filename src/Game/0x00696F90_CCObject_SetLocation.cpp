#include "CCObject.h"
#include "CCArea.h"

// FUNCTION: 0x00696F90
void CCObject::SetLocation(CCArea* area, void* position, int flag)
{
    CCArea* cur = Area();
    int removed = 0;
    if (cur == 0 || cur != area || flag == 1) {
        removed = 1;
        RemoveFromArea();
    }
    if (area != 0) {
        SetPosition((const Math::Vector4f*)position, true);
        if (removed == 1) {
            areaId = area->CGameObject_data.Get();
            if (flag == removed)
                area->AddObject(CGameObject_data.Get(), 0);
            else
                area->AddObject(CGameObject_data.Get(), 1);
            if ((unsigned char)IsActive() && visible != 0)
                AddToScene(area->scene);
        }
        area->AddObjectToTeam(this, teamId);
        UpdateAILevel();
        ApplyAllEffects(0);
    }
}
