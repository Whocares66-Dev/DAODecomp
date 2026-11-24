#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
// Isolate the incidental Object declaration supplied by Dependency.h.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"  // verified class header (tools/adopt.py)
#undef Object
namespace GraphicsStructures {
class Dependency;
class Object;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    __declspec(noinline) void GetVectorRange(T** outBegin, T** outEnd) {
        *outBegin = first;
        *outEnd = last;
    }
private:
    int unk0;
    T* first;
    T* last;
};
}

namespace Graphics {




class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void OnObjectAttached(IBaseObject* childInterface);
};
}

namespace GraphicsStructures {
class RemoteMaterial;

class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    void ApplyRemoteMaterial(RemoteMaterial* material);
    virtual void OnObjectAttached(Graphics::IBaseObject* childInterface);
private:
    int pad0[(0x264 - 0x0c) / 4];
    ECBase::ECDynArray<Dependency*> dependents;
    int pad1[(0x2f4 - 0x264 - sizeof(ECBase::ECDynArray<Dependency*>)) / 4];
    RemoteMaterial* remoteMaterial;
};
}

// FUNCTION: 0x00549970
void GraphicsStructures::Object::OnObjectAttached(Graphics::IBaseObject* childInterface)
{
    typedef char (__thiscall *DependencyPredicate)(Dependency*);
    bool found = false;
    GraphicsStructures::Object* obj = static_cast<GraphicsStructures::Object*>(childInterface);
    if (obj != 0) {
        RemoteMaterial* material = obj->remoteMaterial;
        if (material != 0) {
            Dependency** begin;
            Dependency** end;
            dependents.GetVectorRange(&begin, &end);
            while (begin != end) {
                if ((*reinterpret_cast<DependencyPredicate**>(*begin))[6](*begin) == 1 && static_cast<GraphicsStructures::ObjectAttachDependency*>(*begin)->follower == reinterpret_cast<DependencyObjectHeaderView*>(obj)) {
                    found = true;
                }
                ++begin;
            }
            if (found) {
                ApplyRemoteMaterial(material);
            }
        }
    }
}
