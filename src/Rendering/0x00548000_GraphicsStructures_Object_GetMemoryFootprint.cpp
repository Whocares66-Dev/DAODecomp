extern "C" void _ReadBarrier();
extern "C" void _WriteBarrier();
#pragma intrinsic(_ReadBarrier, _WriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
namespace Physics { class PhysicsObject; }
namespace Animation { class ModelAnimationTree; }
namespace GraphicsStructures { class Dependency; class TriggerSubObject; class ObjectNode; }

#include "Graphics/MaterialArtVector4f.h"
#include "GraphicsStructures/ExportValue.h"

namespace Animation {
class ModelAnimationTree {
public:
    virtual ~ModelAnimationTree();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};
}

namespace GraphicsStructures {
class Dependency {
public:
    virtual ~Dependency();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

class TriggerSubObject {
public:
    virtual ~TriggerSubObject();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

__forceinline void GetExportFootprint(ExportValue& value, unsigned* system, unsigned* other)
{
    Graphics::MaterialArtVector4f* material =
        reinterpret_cast<Graphics::MaterialArtVector4f*>(&value);
    switch (value.valueType) {
    case 0:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint(system, other);
        _ReadBarrier();
        break;
    case 1:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint(system, other);
        _WriteBarrier();
        break;
    case 2:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint(system, other);
        _ReadWriteBarrier();
        break;
    case 3:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint(system, other);
        break;
    }
}
}

namespace Physics {
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    int pad[2];
    __forceinline unsigned Size() const { if (first == 0) return 0; return unsigned(last-first); }
    __forceinline T& at(unsigned i) { if (!(i < Size())) _invalid_parameter_noinfo(); return *(first+i); }
    __forceinline T& operator[](unsigned i) { if (i < Size()) return at(i); return s_default; }
    static T s_default;
};
}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(unsigned int* system, unsigned int* other);
private:
    char pad0[0x20 + 8 - 12];
    int unk20;
    char pad1[0x50 - 0x24];
    ObjectNode* rootNode;
    char pad2[0x16c - 0x54];
    int textureVariantSize;
    char pad3[0x178 - 0x170];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
    char pad4[0x1b4 - 0x188];
    Physics::PhysicsObject* physicsObject;
    char pad5[0x1d0 - 0x1b8];
    ECBase::ECDynArray<GraphicsStructures::ExportValue> exportValues;
    char pad6[0x1f4 - 0x1e0];
    ECBase::ECDynArray<Dependency*> dependencies;
    char pad7[0x240 - 0x204];
    TriggerSubObject* triggerSubObject;
    char pad8[0x2ec - 0x244];
    void* remoteMaterial;
public:
    static ExportValue s_nullExportValue;
};
}

// FUNCTION:0x00548000
void GraphicsStructures::Object::GetMemoryFootprint(unsigned int* system, unsigned int* other)
{
    unsigned i;
    unsigned int* po = other;
    unsigned int* ps = system;
    unsigned count;
    unsigned sys, oth;
    *ps = 0;
    *po = 0;
    *ps += 0x310;
    *ps += unk20 * 2;
    *ps += textureVariantSize * 2;
    if (rootNode != 0) {
        ((Graphics::IMemoryFootprint*)((char*)rootNode + 0xc))->GetMemoryFootprint(&sys, &oth);
        *ps += sys;
        *po += oth;
    }
    {
        count = animationTrees.Size();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i) {
            animationTrees[i]->GetMemoryFootprint(&sys, &oth);
            *ps += sys;
            *po += oth;
        }
    }
    if (physicsObject != 0) {
        physicsObject->GetMemoryFootprint(&sys, &oth);
        *ps += sys;
        *po += oth;
    }
    {
        count = exportValues.Size();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i) {
            ExportValue* e;
            if (i < exportValues.Size()) {
                e = &exportValues.first[i];
            } else {
                e = &s_nullExportValue;
            }
            GetExportFootprint(*e, &sys, &oth);
            *ps += sys;
            *po += oth;
        }
    }
    {
        count = dependencies.Size();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i) {
            dependencies[i]->GetMemoryFootprint(&sys, &oth);
            *ps += sys;
            *po += oth;
        }
    }
    if (triggerSubObject != 0) {
        triggerSubObject->GetMemoryFootprint(&sys, &oth);
        *ps += sys;
        *po += oth;
    }
    if (remoteMaterial != 0) {
        *ps += 0x40;
    }
}
