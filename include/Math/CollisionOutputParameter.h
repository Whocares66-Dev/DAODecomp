#pragma once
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
    virtual ~CollisionOutputParameter();
    virtual void Reset();
    void *operator=(void *src);
    CollisionOutputParameter(void *src);
    CollisionOutputParameter()
    {
        i3C = 0;
        point.Set(0.0f, 0.0f, 0.0f);
        normal.Set(0.0f, 0.0f, 1.0f);
        i20 = 0;
        i24 = 0;
        i28 = -1;
        i2C = 0;
        f30 = 0.0f;
        i4 = 0;
        i34 = -1;
        i38 = -1;
    }
    __forceinline int GetId() const
    {
        return id34;
    }
    __forceinline bool IsFlag() const
    {
        return flag ? true : false;
    }

    union {
        int i4;
        volatile int unk4;
    };
    union {
        Point3 point;
        struct
        {
            union {
                float f8;
                volatile float unk8;
            };
            union {
                float fC;
                volatile float unkC;
            };
            union {
                float f10;
                volatile float unk10;
            };
        };
    };
    union {
        Point3 normal;
        struct
        {
            union {
                float f14;
                volatile float unk14;
            };
            union {
                float f18;
                volatile float unk18;
            };
            union {
                float f1C;
                volatile float unk1C;
            };
        };
    };
    union {
        int i20;
        volatile int unk20;
        struct
        {
            unsigned flags0 : 2;
            unsigned flag : 1;
            unsigned flagsRest : 29;
        };
    };
    union {
        int i24;
        volatile int unk24;
    };
    union {
        int i28;
        volatile int unk28;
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
        int i34;
        int id34;
        volatile int unk34;
    };
    union {
        int i38;
        volatile int unk38;
    };
    union {
        int i3C;
        volatile int unk3C;
    };
};
} // namespace Math
