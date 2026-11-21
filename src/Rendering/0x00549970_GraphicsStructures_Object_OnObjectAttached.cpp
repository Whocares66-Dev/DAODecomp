#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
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
class Dependency {
public:
    virtual ~Dependency();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual char vf18();
    int pad0[(0x2c - 4) / 4];
    Object* owner;
};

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
    bool found = false;
    GraphicsStructures::Object* obj = static_cast<GraphicsStructures::Object*>(childInterface);
    if (obj != 0) {
        RemoteMaterial* material = obj->remoteMaterial;
        if (material != 0) {
            Dependency** begin;
            Dependency** end;
            dependents.GetVectorRange(&begin, &end);
            while (begin != end) {
                if ((*begin)->vf18() == 1 && (*begin)->owner == obj) {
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
