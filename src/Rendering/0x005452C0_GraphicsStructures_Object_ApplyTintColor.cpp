extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src);
private:
    float v[4];
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24(const void* tint) = 0;
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned Size() const {
        if (!first) return 0;
        return (unsigned)(last - first);
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T* AtOrDefault(unsigned i) {
        if (i < Size()) return &(*this)[i];
        return &PtrVector_AtOrDefault::s_default;
    }
};
}
namespace GraphicsStructures {
class Object {
public:
    void ApplyTintColor(const void* tint);
    int pad0[0x60 / 4];
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
    int pad1[(0x2C4 - 0x70) / 4];
    Math::VectorUA4f tintColor;
};
}

// FUNCTION: 0x005452C0
void GraphicsStructures::Object::ApplyTintColor(const void* tint)
{
    unsigned count = renderableNodes.Size();
    for (unsigned i = 0; i < count; ++i) {
        (*renderableNodes.AtOrDefault(i))->vf24(tint);
    }
    tintColor.Math::VectorUA4f::VectorUA4f(tint);
}
