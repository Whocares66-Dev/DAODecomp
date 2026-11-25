#include "CCArea.h"
#include "CCObject.h"
#include "AnimBase.h"
#include "Math/Vector4f.h"

// FUNCTION: 0x00697AE0
void CCObject::OnPositionChanged(void* newPosition, int flag)
{
    MoveLinkedObjects();
    if (animBase != 0) {
        animBase->SetPosition(&this->position);
    }
    CCArea* area = Area();
    if (area != 0) {
        area->ResortObjectByX(this);
    }
    worldPositionX.Set(this->position.x);
    worldPositionY.Set(this->position.y);
}
