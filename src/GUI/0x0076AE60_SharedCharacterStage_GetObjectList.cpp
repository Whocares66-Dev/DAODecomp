#include "SharedCharacterStage.h"
#include <vector>



// FUNCTION: 0x0076AE60
ECBase::ECDynArray<CCWayPoint*> SharedCharacterStage::GetObjectList()
{
    return objects;
}
