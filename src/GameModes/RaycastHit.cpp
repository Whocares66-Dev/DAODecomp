#include "World/RaycastHit.h"

// From src/GameModes/0x0070B4F0_World_RaycastHit_operator.cpp
// FUNCTION: 0x0070B4F0
World::RaycastHit &World::RaycastHit::operator=(const RaycastHit &src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    type = src.type;
    objectId = src.objectId;
    isWalkable = src.isWalkable;
    unk1C = src.unk1C;
    ownerSimulatable = src.ownerSimulatable;
    collisionFlags = src.collisionFlags;
    soundMaterial = src.soundMaterial;
    return *this;
}
