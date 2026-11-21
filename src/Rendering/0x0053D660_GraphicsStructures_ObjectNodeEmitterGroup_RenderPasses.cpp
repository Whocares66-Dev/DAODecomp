extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Graphics/MaterialSemantic.h"
namespace std {
template<class T> struct vector {
    T* first;
    T* last;
    T* end;
    static T s_default;
    struct iterator {
        const vector* owner;
        T* ptr;
        __forceinline iterator(T* p, const vector* c) : owner(c), ptr(p) {}
        __forceinline iterator& operator+=(int n) { ptr += n; return *this; }
        __forceinline iterator operator+(int n) const { iterator tmp = *this; return tmp += n; }
        __forceinline T& operator*() const { return *ptr; }
    };
    __forceinline iterator begin() { return iterator(first,this); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(begin()+i); }
    __forceinline T& at(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T& AtOrDefault(unsigned i) { if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return s_default; }
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Graphics {
class MaterialPass;
class MaterialTechnique : public IMemoryFootprint {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual MaterialPass* GetPass(unsigned int index);
};

class IBaseObject : public IMemoryFootprint {
public:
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
    virtual unsigned GetFlags();
};

class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    virtual void GetVertexCount();
    virtual void vf8();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void* context);
    virtual SmartData::Attribute* GetMaterialInstance();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual IBaseObject* GetOwnerObject();
    virtual void vf3C();
    virtual void vf40();
    virtual void RenderPasses(void* a, MaterialPass* pass, void* c);
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter;

class ObjectNodeEmitterGroup {
public:
    void RenderPasses(void* a, void* pass, void* c);
    char pad0[0xc4];
    std::vector<ObjectNodeEmitter*> emitterList;
};
}

// FUNCTION: 0x0053D660
void GraphicsStructures::ObjectNodeEmitterGroup::RenderPasses(void* a, void* pass, void* c)
{
    unsigned count;
    if (emitterList.first == 0)
        *(volatile unsigned*)&count = 0;
    else
        *(volatile unsigned*)&count = emitterList.last - emitterList.first;
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter* e = emitterList.at(i);
        SmartData::Attribute* attr = ((Graphics::IRenderableNode*)((char*)e + 0x180))->GetMaterialInstance();
        if (attr != 0) {
            Graphics::MaterialTechnique* t = (Graphics::MaterialTechnique*)
                ((Graphics::MaterialSemantic*)((SmartData::Attribute*)attr)->Get())->GetTechnique();
            Graphics::MaterialPass* r = t->GetPass((unsigned)c);
            if (r != 0) {
                e = emitterList.AtOrDefault(i);
                Graphics::IBaseObject* m =
                    ((Graphics::IRenderableNode*)((char*)e + 0x180))->GetOwnerObject();
                unsigned flags = m->GetFlags();
                if ((flags & 0x20) != 0) {
                    e = emitterList.AtOrDefault(i);
                    ((Graphics::IRenderableNode*)((char*)e + 0x180))->RenderPasses(a, r, c);
                }
            }
        }
    }
}




