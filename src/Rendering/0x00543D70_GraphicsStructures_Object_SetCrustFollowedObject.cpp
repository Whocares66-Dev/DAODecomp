#include "GraphicsStructures/Object.h"
namespace GraphicsStructures {
class CrustHookMap {
public:
    int pad0[0x14 / 4];
    void* followedObject;
};


}

// FUNCTION: 0x00543D70
void GraphicsStructures::Object::SetCrustFollowedObject(void* target)
{
    if (crustMap != 0 && target != 0)
        crustMap->followedObject = target;
}
