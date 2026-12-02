#include "Math/CollisionOutputParameter.h"

// From src/Core/0x00538140_Math_CollisionOutputParameter_operator.cpp
// FUNCTION: 0x00538140
void *Math::CollisionOutputParameter::operator=(void *src)
{
    Math::CollisionOutputParameter *s = (Math::CollisionOutputParameter *)src;
    volatileWrittenFields = s->volatileWrittenFields;
    pointX = s->pointX;
    pointY = s->pointY;
    pointZ = s->pointZ;
    normalX = s->normalX;
    normalY = s->normalY;
    normalZ = s->normalZ;
    collisionMask = s->collisionMask;
    ownerSimulatable = s->ownerSimulatable;
    objectId = s->objectId;
    i2C = s->i2C;
    f30 = s->f30;
    roomId = s->roomId;
    soundMaterial = s->soundMaterial;
    physicsActor = s->physicsActor;
    return this;
}

// From src/Core/0x00538330_Math_CollisionOutputParameter_Reset.cpp
// FUNCTION: 0x00538330
void Math::CollisionOutputParameter::Reset()
{
    float z = 0.0f;
    volatilePhysicsActor = 0;
    volatilePointX = z;
    volatilePointY = z;
    volatilePointZ = z;
    volatileNormalX = z;
    volatileNormalY = z;
    volatileNormalZ = 1.0f;
    volatileCollisionMask = 0;
    volatileOwnerSimulatable = 0;
    unk30 = z;
    volatileObjectId = -1;
    unk2C = 0;
    volatileWrittenFields = 0;
    volatileRoomId = -1;
    volatileSoundMaterial = -1;
}

// From
// src/Core/0x00538820_Math_CollisionOutputParameter_CollisionOutputParameter.cpp
// FUNCTION: 0x00538820
Math::CollisionOutputParameter::CollisionOutputParameter(void *src)
{
    Math::CollisionOutputParameter *s = (Math::CollisionOutputParameter *)src;
    volatileWrittenFields = s->volatileWrittenFields;
    pointX = s->pointX;
    pointY = s->pointY;
    pointZ = s->pointZ;
    normalX = s->normalX;
    normalY = s->normalY;
    normalZ = s->normalZ;
    collisionMask = s->collisionMask;
    ownerSimulatable = s->ownerSimulatable;
    objectId = s->objectId;
    i2C = s->i2C;
    f30 = s->f30;
    roomId = s->roomId;
    soundMaterial = s->soundMaterial;
    physicsActor = s->physicsActor;
}

// From
// src/Core/0x0069F740_Math_CollisionOutputParameter_CollisionOutputParameter.cpp
// FUNCTION: 0x0069F740
Math::CollisionOutputParameter::~CollisionOutputParameter()
{
}
