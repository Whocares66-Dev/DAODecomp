#pragma once
namespace Physics
{
class ISimulatable;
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
        return *this;
    }
    struct ZeroInitTag
    {
    };
    CollisionOutputParameter(const CollisionOutputParameter &src)
    {
        writtenFields = src.writtenFields;
        pointX = src.pointX;
        pointY = src.pointY;
        pointZ = src.pointZ;
        normalX = src.normalX;
        normalY = src.normalY;
        normalZ = src.normalZ;
        collisionMask = src.collisionMask;
        ownerSimulatable = src.ownerSimulatable;
        objectId = src.objectId;
        i2C = src.i2C;
        f30 = src.f30;
        roomId = src.roomId;
        soundMaterial = src.soundMaterial;
        physicsActor = src.physicsActor;
    }
    CollisionOutputParameter(void *src);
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
        const_cast<int &>(volatileWrittenFields) = 0;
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

    union {
        int writtenFields;
        volatile int volatileWrittenFields;
    };
    union {
        Point3 point;
        struct
        {
            union {
                float pointX;
                volatile float volatilePointX;
            };
            union {
                float pointY;
                volatile float volatilePointY;
            };
            union {
                float pointZ;
                volatile float volatilePointZ;
            };
        };
    };
    union {
        Point3 normal;
        struct
        {
            union {
                float normalX;
                volatile float volatileNormalX;
            };
            union {
                float normalY;
                volatile float volatileNormalY;
            };
            union {
                float normalZ;
                volatile float volatileNormalZ;
            };
        };
    };
    union {
        int collisionMask;
        volatile int volatileCollisionMask;
        struct
        {
            unsigned flags0 : 2;
            unsigned flag : 1;
            unsigned flagsRest : 29;
        };
    };
    union {
        Physics::ISimulatable *ownerSimulatable;
        Physics::ISimulatable *volatile volatileOwnerSimulatable;
    };
    union {
        int objectId;
        volatile int volatileObjectId;
    };
    union {
        int i2C;
        volatile int unk2C;
    };
    union {
        float f30;
        volatile float unk30;
    };
    union {
        int roomId;
        volatile int volatileRoomId;
    };
    union {
        int soundMaterial;
        volatile int volatileSoundMaterial;
    };
    union {
        int physicsActor;
        volatile int volatilePhysicsActor;
    };
};
} // namespace Math
