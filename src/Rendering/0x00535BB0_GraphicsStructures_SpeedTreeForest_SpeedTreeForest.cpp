#include <xmmintrin.h>
#define Vector4f SphereVector4f
#include "Math/Sphere.h"  // verified class header (tools/adopt.py)
#undef Vector4f
#include "Math/AABB.h"  // verified class header (tools/adopt.py)
// Isolate the culler header's legacy collision facades.
#define CollisionObject CullerCollisionObject
#define AABB CullerAABB
#include "Renderer/ICuller.h"  // verified class header (tools/adopt.py)
#undef AABB
#undef CollisionObject
#define Vector4f MatrixVector4f
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

#undef Vector4f

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    int _Mypad;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

class wstring {
public:
    wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
    ~wstring();
};
}

class Stub {
public:
    void* ClearDword_0x0();
    int pad[2];
};
namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void Render(void*) = 0;
    virtual void* GetMaterialInstance() = 0;
    virtual void vf1C() = 0;
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void GetUserParamName();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual bool GetWorldBoundingSphere(void*);
    virtual void vf80();
    virtual void vf84();
    virtual ~IRenderableNode();
    IRenderableNode();
    Stub data;
    int unkC;
    std::vector<unsigned int> items;
    void* umbraBlock;
    unsigned int flags;
    int unk28;
};
}

__forceinline Graphics::IRenderableNode::IRenderableNode() : items((data.ClearDword_0x0(), unkC = -1, 0)) {
    umbraBlock = 0; flags = 0x20000; unk28 = -1;
}

// Preserve the originally inlined AABB initialization.
__forceinline Math::CollisionObject::~CollisionObject() {}
__forceinline Math::AABB::AABB()
    : min(Vector4f::ZeroXYZ), max(Vector4f::ZeroXYZ), center(Vector4f::ZeroXYZ) {}

static __forceinline void SetMin(Math::AABB& box, float v) {
    box.min.x = v; box.min.y = v; box.min.z = v; box.UpdateCenter();
}
static __forceinline void SetMax(Math::AABB& box, float v) {
    box.max.x = v; box.max.y = v; box.max.z = v; box.UpdateCenter();
}

namespace Renderer {
class LightState {
public:
    LightState();
    ~LightState();
    int pad[0x210 / 4];
};

}

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

struct Mat4 {
    Vec4f r0, r1, r2, r3;
};

namespace GraphicsStructures {
class SpeedTreeForest : public Graphics::IRenderableNode {
public:
    SpeedTreeForest(const std::wstring& n, bool collisionForest);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void Render(void*);
    virtual void* GetMaterialInstance();
    virtual void vf1C();
    virtual bool GetWorldBoundingSphere(void*);
    bool collisionForest, allBillboards, drawDisabled;
    int unk30; bool unk34;
    std::vector<void*> modelGroups;             // +0x38
    struct ZeroInt { int value; ZeroInt() : value(0) {} } drawFlags;                     // +0x48
    std::wstring name;                          // +0x4C
    ZeroInt lastGroup;                            // +0x68
    int pad6C;                                  // +0x6C
    struct Position { float x,y,z,w; Position() : x(0), y(0), z(0) {} } position;
    /* float unk70;                                // +0x70
    float unk74;                                // +0x74
    float unk78;                                // +0x78
    float unk7C;                                // +0x7C
    */
    Mat4 matA;                                  // +0x80
    Mat4 matB;                                  // +0xC0
    ZeroInt culler;                               // +0x100
    int pad104[(0x110 - 0x104) / 4];
    Math::Sphere bounds;                        // +0x110
    Renderer::LightState lightState;            // +0x140
    ZeroInt stamp350;                      // +0x350
    int pad354[(0x360 - 0x354) / 4];
    Math::AABB cameraBounds;                    // +0x360
    Math::AABB cameraBounds2;                   // +0x4A0
    int unk5E0[6];                              // +0x5E0
};
}

// FUNCTION: 0x00535BB0
GraphicsStructures::SpeedTreeForest::SpeedTreeForest(const std::wstring& n, bool c)
    : collisionForest(c), allBillboards(false), drawDisabled(false), unk30(0), unk34(false), modelGroups(0), name(), bounds(), lightState()
{
    for (int i = 0; i < 6; ++i) unk5E0[i] = 0;

    SetMin(cameraBounds, 1000000.0f);
    SetMax(cameraBounds, -1000000.0f);
    SetMin(cameraBounds2, 1000000.0f);
    SetMax(cameraBounds2, -1000000.0f);
    name = n;
    {
        Mat4* m = (Mat4*)Math::Matrix4x4f::GetIdentity();
        *(__m128*)&matA.r0 = *(__m128*)&m->r0;
        *(__m128*)&matA.r1 = *(__m128*)&m->r1;
        *(__m128*)&matA.r2 = *(__m128*)&m->r2;
        *(__m128*)&matA.r3 = *(__m128*)&m->r3;
    }
    {
        Mat4* m = (Mat4*)Math::Matrix4x4f::GetIdentity();
        *(__m128*)&matB.r0 = *(__m128*)&m->r0;
        *(__m128*)&matB.r1 = *(__m128*)&m->r1;
        *(__m128*)&matB.r2 = *(__m128*)&m->r2;
        *(__m128*)&matB.r3 = *(__m128*)&m->r3;
    }
    Position zero; *(__m128*)&position = *(__m128*)&zero;
    culler.value = (int)Renderer::ICuller::Create(0);
}
