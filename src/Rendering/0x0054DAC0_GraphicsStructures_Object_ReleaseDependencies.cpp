// Isolate the incidental Object declaration while adopting Dependency.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object

// The dependency header supplies its own wide-string layout.
#define wstring StandardWideString
#include <vector>
#undef wstring
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"

namespace Graphics {
class IBaseObject : public IMemoryFootprint {
public:
    virtual void vf08();
    virtual void GetModelName();
    virtual void SetPlace();
    virtual void SetPlaceXYZ();
    virtual void SetPlaceTeleport();
    virtual void SetOrientation();
    virtual void SetTextureVariant();
    virtual void GetTexturedMeshNames();
    virtual void SetLightmapOnMeshNodes();
    virtual void ApplyLightmapRecords();
    virtual void vfunction12();
    virtual void GetPlaceAdj();
    virtual void GetOrientationAdj();
    virtual void vf3C();
    virtual void vf40();
    virtual void IsInScene();
    virtual void AsAnimatable();
    virtual void AsAnimatable2();
    virtual void AsSimulatable();
    virtual void AsSimulatable2();
    virtual void AsRenderable();
    virtual void AsRenderable2();
    virtual void AsFaceAnimatable();
    virtual void GetSingleMeshInterface();
    virtual void GetNodesOfKind();
    virtual void GetCrustMap();
    virtual void FindRenderableNodeByName();
    virtual void HasNodeOfKind();
    virtual void FindCrustHookNodeByName();
    virtual void FindCrustHookNode();
    virtual void vf80();
    virtual void vf84();
    virtual void HasTriggerSubObject();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void SetRoom();
    virtual void SetRoomId();
    virtual void SetFlagBits();
    virtual void ClearFlagBits();
    virtual void GetFlags();
    virtual void SetRootNodeScale();
    virtual void SetUniformScale();
    virtual void GetWorldBoundingBoxCornersAdj();
    virtual void vfB4();
    virtual void GetBoundsBoxInterface();
    virtual void GetWorldBoundingSphereAdj();
    virtual void CreateCopy();
    virtual void SetMorph();
    virtual void ApplyMorphByName();
    virtual void ClearMorph();
    virtual void AddMorphTargets();
    virtual void BindEmittersToPhysics();
    virtual void UnbindEmittersFromPhysics(IBaseObject* owner);
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    void DeleteAll(bool deleteElements);
    T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
    static T s_default;
};
}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    void ReleaseDependencies();
private:
    int pad0[(0x1F8 - 0x0C) / 4];
    ECBase::ECDynArray<Dependency*> dependencies;
};
}

// FUNCTION: 0x0054DAC0
void GraphicsStructures::Object::ReleaseDependencies()
{
    ECBase::ECDynArray<Dependency*>& deps = dependencies;
    unsigned count = deps.size();
    unsigned i = 0;
    if (count > 0) {
        do {
            Dependency* d = deps[i];
            // This caller uses the no-argument form of the OnDetached slot.
            typedef void (__thiscall *OnDetachedMethod)(Dependency*);
            (*reinterpret_cast<OnDetachedMethod**>(d))[8](d);
            Graphics::IBaseObject* self = this;
            reinterpret_cast<Object*>(d->target)->UnbindEmittersFromPhysics(self);
            d->Detach();
            ++i;
        } while (i < (unsigned)count);
    }
    dependencies.DeleteAll(false);
}
