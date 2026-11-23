#include "ECBase/ECString.h"
#include <vector>
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Physics/ISimulatable.h"
#include "FacialAnimation/IFaceAnimatable.h"

namespace std {
template<> vector<GraphicsStructures::ObjectNodeCrust*>::size_type
vector<GraphicsStructures::ObjectNodeCrust*>::size() const;
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline unsigned inlineSize() const {
        return this->_Myfirst == 0 ? 0 : (unsigned)(this->_Mylast - this->_Myfirst);
    }

    __forceinline T& element(unsigned index) {
        if (!(index < inlineSize()))
            _invalid_parameter_noinfo();
        return this->_Myfirst[index];
    }

    __forceinline T& operator[](unsigned index) {
        if (index < inlineSize())
            return element(index);
        return s_default;
    }
};
}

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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void IsInScene();
    virtual void AsAnimatable();
    virtual void AsAnimatable() const;
    virtual void AsSimulatable();
    virtual void AsSimulatable() const;
    virtual void AsRenderable();
    virtual void AsRenderable() const;
    virtual void AsFaceAnimatable();
    virtual void GetSingleMeshInterface();
    virtual void GetNodesOfKind();
    virtual void GetCrustMap();
    virtual void FindRenderableNodeByName();
    virtual void HasNodeOfKind();
    virtual GraphicsStructures::ObjectNodeCrust* FindCrustHookNodeByName(int hookId, const ECBase::ECString& name) = 0;
};
}

namespace GraphicsStructures {
typedef ECBase::ECDynArray<ObjectNodeCrust*> CrustNodes;

class CrustHookMap {
public:
    void** FindSlot(unsigned int hookId);
};

class Object : public Graphics::IAnimatable, public Graphics::IRenderable,
               public Graphics::IBaseObject, public Physics::ISimulatable,
               public FacialAnimation::IFaceAnimatable {
public:
    virtual ObjectNodeCrust* FindCrustHookNodeByName(int hookId, const ECBase::ECString& name);

private:
    char pad14[0x274 - 0x14];
    CrustHookMap* crustMap;
};

// FUNCTION: 0x00547D60
ObjectNodeCrust* Object::FindCrustHookNodeByName(int hookId, const ECBase::ECString& name)
{
    if (crustMap) {
        CrustNodes* nodes = static_cast<CrustNodes*>(*crustMap->FindSlot(hookId));
        if (nodes) {
            for (unsigned i = 0; i < nodes->size(); ++i) {
                if (*static_cast<ECBase::ECString*>((*nodes)[i]->GetName()) == name) {
                    return (*nodes)[i];
                }
            }
        }
    }
    return 0;
}
}
