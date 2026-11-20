#include <xmmintrin.h>
#include <string.h>
namespace Math {
class __declspec(align(16)) Vector4f {
public:
    union {
        __m128 m;
        struct { float x, y, z, w; };
    };
    Vector4f& operator=(const Vector4f& o) { m = o.m; return *this; }
};
class AABB {
public:
    AABB()
    {
        boundsMin.x = 0.0f; boundsMin.y = 0.0f; boundsMin.z = 0.0f;
        boundsMax.x = 0.0f; boundsMax.y = 0.0f; boundsMax.z = 0.0f;
        center.x = 0.0f; center.y = 0.0f; center.z = 0.0f;
    }
    virtual ~AABB() {}
    int pad[(0x110 - 0x10) / 4];
    Vector4f boundsMin;
    Vector4f boundsMax;
    Vector4f center;
    void SetFromPoints(const void* points, unsigned int stride, unsigned int count);
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* At(unsigned int index);
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
template <class T>
class Array {
public:
    Array(unsigned int capacity = 0);
    ~Array();
    void SetSize(unsigned int count);
    int pad[3];
};

class TriggerSubObject : public Graphics::IMemoryFootprint {
public:
    TriggerSubObject(const void* srcPoints, const void* srcCorners, unsigned int pointCount, unsigned int cornerCount);
    virtual ~TriggerSubObject() throw();
    virtual void GetMemoryFootprint(int* a, int* b);
    Array<Math::Vector4f> triangleCorners;   // +0x4
    Array<Math::Vector4f> points;            // +0x10
    Math::AABB collision;                    // +0x20
};
}

__forceinline void LoadVector3(Math::Vector4f& v, const void* p)
{
    if (!p)
        memset(&v, 0, 12);
    else
        memcpy(&v, p, 12);
}

// FUNCTION: 0x00543750
GraphicsStructures::TriggerSubObject::TriggerSubObject(const void* srcPoints, const void* srcCorners, unsigned int pointCount, unsigned int cornerCount)
{
    triangleCorners.SetSize(cornerCount);
    points.SetSize(pointCount);
    for (int i = 0; i < (int)cornerCount; ++i) {
        Math::Vector4f v;
        LoadVector3(v, &((const Math::Vector4f*)srcCorners)[i]);
        *((ECBase::ECDynArray<Math::Vector4f>*)&triangleCorners)->At(i) = v;
    }
    for (int i = 0; i < (int)pointCount; ++i) {
        Math::Vector4f v;
        LoadVector3(v, &((const Math::Vector4f*)srcPoints)[i]);
        *((ECBase::ECDynArray<Math::Vector4f>*)&points)->At(i) = v;
    }
    collision.SetFromPoints(srcPoints, 0x10, pointCount);
}
