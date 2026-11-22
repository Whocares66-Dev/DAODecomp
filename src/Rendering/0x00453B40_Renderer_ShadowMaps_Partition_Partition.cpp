
#include <xmmintrin.h>
#include "Math/AABB.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class vector {
public:
    vector() {}
    explicit vector(unsigned int n);
    ~vector();
private:
    int pad[4];
};
}

namespace Math {

struct __declspec(align(16)) Matrix4x4f {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    static void* GetIdentity();
    Matrix4x4f() { __m128* m = (__m128*)GetIdentity(); row0=m[0]; row1=m[1]; row2=m[2]; row3=m[3]; }
};

// Plane's shared header also declares an incompatible Math::Vector3.
// Keep the plane layout here while using the verified AABB declarations.
struct N3 { float v[3]; N3(float z = 1) { v[0]=0; v[1]=0; v[2]=z; } };
class Plane {
public:
    virtual ~Plane();
    Plane();
    char pad0[12];
    N3 n;
    float distance;
};

struct ZeroVector4f : Vector4f {
    ZeroVector4f() : Vector4f(ZeroXYZ) {}
};

inline AABB::AABB()
{
    min.x = 0.0f; min.y = 0.0f; min.z = 0.0f;
    max.x = 0.0f; max.y = 0.0f; max.z = 0.0f;
    center.x = 0.0f; center.y = 0.0f; center.z = 0.0f;
}

}

namespace Umbra {
class Camera {
public:
    static Camera* create();
    void setBitMask(int mask);
};
}

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    Partition();

private:
    Math::Matrix4x4f projection;
    Math::Matrix4x4f projectionView;
    Math::Matrix4x4f textureMatrix;
    float sliceStart;
    float sliceEnd;
    int pad0[2];
    Math::ZeroVector4f sliceCorners[8];
    Math::Plane endPlane;
    Math::AABB sliceBounds;
    Math::AABB sliceWorldBounds;
    Math::AABB casterBounds;
    Math::AABB previousCasterBounds;
    int unk670;
    int unk674;
    bool previousBoundsValid;
    unsigned int casterCount;
    void* umbraCamera;
    int pad1[(0x690 - 0x684) / 4];
    Math::Vector4f sliceCenter;
    void* shadowTarget;
    void* clearFilter;
    void* blurStage;
    float depthReachFactor;
    float depthReach;
    std::vector<unsigned int> invisibleCasters;
    int pad2[(0x6D0 - 0x6C4) / 4];
};

}
}

// FUNCTION: 0x00453B40
Renderer::ShadowMaps::Partition::Partition()
    : sliceStart(0), sliceEnd(1), unk670(0), unk674(-1), previousBoundsValid(false), casterCount(0), umbraCamera(0), sliceCenter(Math::Vector4f::ZeroXYZ), shadowTarget(0), clearFilter(0), blurStage(0), depthReachFactor(3), invisibleCasters(0)
{
    Umbra::Camera* cam = Umbra::Camera::create();
    umbraCamera = cam;
    cam->setBitMask(1);
}
