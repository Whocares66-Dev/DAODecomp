#pragma once
#include "ECBase/ECDynArray.h"

namespace Physics
{
class ISimulatable;
class IPhysicsActor;
}
namespace Math
{
class CollisionOutputParameter
{
  public:
    // The hit point and the normal: a plain triple of floats (a union member, so
    // no constructor), set through an inline member in the exe (CWalkHitInfo's
    // constructor 0x006A43F0). It is not ::Vector3 (Math/Vector3.h), whose empty
    // constructor cannot sit in a union.
    struct Point3
    {
        float x, y, z;
        __forceinline Point3 &CopyFrom(const Point3 &o)
        {
            x = o.x;
            y = o.y;
            z = o.z;
            return *this;
        }
        void Set(float _x, float _y, float _z)
        {
            x = _x;
            y = _y;
            z = _z;
        }
    };
    virtual ~CollisionOutputParameter()
    {
    }
    virtual void Reset();
    CollisionOutputParameter &operator=(const CollisionOutputParameter &src)
    {
        const CollisionOutputParameter *s = &src;
        writtenFields = s->writtenFields;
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
        return *this;
    }
    struct ZeroInitTag
    {
    };
    CollisionOutputParameter(const CollisionOutputParameter &src)
    {
        writtenFields = src.writtenFields;
        point.CopyFrom(src.point);
        normal.CopyFrom(src.normal);
        collisionMask = src.collisionMask;
        ownerSimulatable = src.ownerSimulatable;
        objectId = src.objectId;
        i2C = src.i2C;
        f30 = src.f30;
        roomId = src.roomId;
        soundMaterial = src.soundMaterial;
        physicsActor = src.physicsActor;
    }
    CollisionOutputParameter(CollisionOutputParameter *src);
    __forceinline CollisionOutputParameter(ZeroInitTag)
    {
        pointX = 0.0f;
        pointY = 0.0f;
        physicsActor = 0;
        pointZ = 0.0f;
        collisionMask = 0;
        normalX = 0.0f;
        ownerSimulatable = 0;
        normalY = 0.0f;
        objectId = -1;
        i2C = 0;
        normalZ = 1.0f;
        writtenFields = 0;
        roomId = -1;
        soundMaterial = -1;
        f30 = 0.0f;
    }
    CollisionOutputParameter()
    {
        physicsActor = 0;
        point.Set(0.0f, 0.0f, 0.0f);
        normal.Set(0.0f, 0.0f, 1.0f);
        collisionMask = 0;
        ownerSimulatable = 0;
        objectId = -1;
        i2C = 0;
        f30 = 0.0f;
        writtenFields = 0;
        roomId = -1;
        soundMaterial = -1;
    }
    __forceinline int GetId() const
    {
        return roomId;
    }
    __forceinline bool IsFlag() const
    {
        return flag ? true : false;
    }

    int writtenFields;
    union {
        Point3 point;
        struct
        {
            float pointX, pointY, pointZ;
        };
    };
    union {
        Point3 normal;
        struct
        {
            float normalX, normalY, normalZ;
        };
    };
    union {
        int collisionMask;
        struct
        {
            unsigned flags0 : 2;
            unsigned flag : 1;
            unsigned flagsRest : 29;
        };
    };
    Physics::ISimulatable *ownerSimulatable;
    int objectId;
    int i2C;
    float f30;
    int roomId;
    int soundMaterial;
    Physics::IPhysicsActor *physicsActor;
};
} // namespace Math

// IAreaLayout.cpp (0x005D1DA0, 0x005CFC70).
template <> ECBase::ECDynArray<Math::CollisionOutputParameter>::ECDynArray(unsigned int count);
template <> Math::CollisionOutputParameter *ECBase::ECDynArray<Math::CollisionOutputParameter>::At(unsigned int index);
