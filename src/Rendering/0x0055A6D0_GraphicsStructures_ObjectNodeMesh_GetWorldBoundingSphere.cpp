#include <xmmintrin.h>
#include "Math/Sphere.h"  // verified class header (tools/adopt.py)
namespace Math {

struct __declspec(align(16)) Vec { float x,y,z,w; };
class AABB {
public:
    virtual ~AABB() {}
    int p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16, p17, p18, p19, p20, p21, p22, p23, p24, p25, p26, p27, p28, p29, p30, p31, p32, p33, p34, p35, p36, p37, p38, p39, p40, p41, p42, p43, p44, p45, p46, p47, p48, p49, p50, p51, p52, p53, p54, p55, p56, p57, p58, p59, p60, p61, p62;
    Vec a, b, c;
    AABB() { a.x=0; a.y=0; a.z=0; b.x=0; b.y=0; b.z=0; c.x=0; c.y=0; c.z=0; }
};
}
class Transformable { public: void TransformPositionInPlace(float*); };
namespace Graphics {
class IRenderableNode { public: virtual void vf0(); virtual void vf4(); virtual float* GetWorldMatrix(); };
}
namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void GetBounds(void*, void*);
    char pad[0x164-4]; Math::Sphere* boundSphere;
};
class ObjectNodeMesh {
public:
    unsigned char GetWorldBoundingSphere(void* sphere);
};
}
// FUNCTION: 0x0055A6D0
unsigned char GraphicsStructures::ObjectNodeMesh::GetWorldBoundingSphere(void* sphere)
{
    Graphics::IRenderableNode* render = reinterpret_cast<Graphics::IRenderableNode*>(this);

    if (reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this)-0x180)->boundSphere) {
        *static_cast<Math::Sphere*>(sphere) = *reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this)-0x180)->boundSphere;
    } else {
        Math::AABB aabb;
        reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this)-0x180)->GetBounds(sphere, &aabb);
        float* matrix = render->GetWorldMatrix();
        static_cast<Transformable*>(sphere)->TransformPositionInPlace(matrix);
    }
    return 1;
}


