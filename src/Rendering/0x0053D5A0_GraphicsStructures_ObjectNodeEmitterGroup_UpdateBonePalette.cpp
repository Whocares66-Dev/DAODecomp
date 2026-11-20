#include <intrin.h>
namespace std {
template<class T> struct vector {
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& at2(unsigned i) { T* p = first; if (i < size()) { _ReadWriteBarrier(); return p[i]; } return s_default; }
    __forceinline T& at(unsigned i) { if (i < size()) return first[i]; return s_default; }
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual IRenderableNode* vf38();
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
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned vfA4();
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter;

class ObjectNodeEmitterGroup {
public:
    void UpdateBonePalette();
    char pad0[0xc4];
    std::vector<ObjectNodeEmitter*> emitterList;
};
}

// FUNCTION: 0x0053D5A0
void GraphicsStructures::ObjectNodeEmitterGroup::UpdateBonePalette()
{
    unsigned count = emitterList.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter** p;
        if (i < emitterList.size())
            p = emitterList.first + i;
        else
            p = &std::vector<ObjectNodeEmitter*>::s_default;
        Graphics::IRenderableNode* r =
            ((Graphics::IRenderableNode*)((char*)*p + 0x180))->vf38();
        unsigned flags = r->vfA4();
        if (flags & 0x20) {
            ((Graphics::IRenderableNode*)((char*)emitterList.at2(i) + 0x180))->vf40();
        }
    }
}

