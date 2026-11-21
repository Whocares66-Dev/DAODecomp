
#include <xmmintrin.h>
#include "Math/Plane.h"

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

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() : x(0), y(0), z(0) {}
};

class AABB {
public:
    AABB() : unk110(0), unk114(0), unk118(0), unk120(0), unk124(0), unk128(0), unk130(0), unk134(0), unk138(0) {}
    virtual ~AABB() {}
    int pad0[0x110 / 4 - 1];
    float unk110;
    float unk114;
    float unk118;
    int gap11c;
    float unk120;
    float unk124;
    float unk128;
    int gap12c;
    float unk130;
    float unk134;
    float unk138;
    int pad2;
};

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
    Math::Vector4f sliceCorners[8];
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
    : sliceStart(0), sliceEnd(1), unk670(0), unk674(-1), previousBoundsValid(false), casterCount(0), umbraCamera(0), shadowTarget(0), clearFilter(0), blurStage(0), depthReachFactor(3), invisibleCasters(0)
{
    Umbra::Camera* cam = Umbra::Camera::create();
    umbraCamera = cam;
    cam->setBitMask(1);
}
