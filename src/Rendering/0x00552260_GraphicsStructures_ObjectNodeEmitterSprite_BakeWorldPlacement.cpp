#include <xmmintrin.h>

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void BakeWorldPlacement();
};
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace GraphicsStructures {
struct ChildList {
    int unk0;
    int first;
    int last;
    int Size() { return first == 0 ? 0 : (last - first) >> 2; }
};
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

union Vec4M {
    __m128 m;
    struct { float x, y, z, w; } f;
};

namespace GraphicsStructures {

class SpriteParticle;
template<class T> class ObjectNodeEmitterSprite {
public:
    virtual void v0();
    virtual void v1();
    virtual void GetWorldTranslation(Vec4* out);
    void BakeWorldPlacement();
private:
    int pad0[(0x10 - 4) / 4];
    ChildList children;
    int pad1[(0x178 - 0x1c) / 4];
    unsigned char pad2;
    unsigned char unk179;
};

}

// FUNCTION: 0x00552260
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement()
{
    float invw;
    Vec4M t;
    Vec4 r;
    float zero = 0.0f;
    r.x = zero;
    r.y = zero;
    r.z = zero;
    r.w = 1.0f;
    GetWorldTranslation(&r);
    if (r.w != 0.0f) {
        invw = 1.0f / r.w;
    } else {
        invw = 1.0f;
    }
    t.f.x = invw * r.x;
    t.f.y = (volatile float&)r.y * invw;
    t.f.z = invw * r.z;
    *(__m128*)((char*)this + 0x460) = t.m;
    *(__m128*)((char*)this + 0x450) = t.m;
    int count = children.Size();
    for (int i = 0; i < count; ++i) {
        ObjectNode **slot = ((unsigned)i < (unsigned)children.Size()) ? ((ObjectNode **)children.first + i) : &ECBase::ECDynArray<ObjectNode *>::s_default;
        (*slot)->BakeWorldPlacement();
    }
    unk179 = 1;
}

