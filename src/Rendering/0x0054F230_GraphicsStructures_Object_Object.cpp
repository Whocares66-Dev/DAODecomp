#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/TriggerSubObject.h"
#include "GraphicsStructures/RemoteMaterial.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/PhysicsObject.h"
#include "Animation/AnimationTask.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "GraphicsStructures/ExportValue.h"

// No headers yet: the classes this unit reaches, as it uses them.
namespace GraphicsStructures { class GraphicsStructuresManager; }
namespace Stub {
// 0x00555810: a jmp to GraphicsStructuresManager::Get (0x00572500), made by the code generator (addr-lib: no code of its own).
GraphicsStructures::GraphicsStructuresManager* GraphicsStructuresManager_Get_0x555810();
}

// the type of the object at +0x254 (its class is not in the library; deleted through its virtual destructor)
class UnnamedVirtualAt254 {
public:
    virtual ~UnnamedVirtualAt254();
};

namespace Umbra {
class ReferenceCount {
public:
    void* getUserPointer();
    void release();
};
}

// the pair (and a third) of Umbra objects Object::umbraProxy (+0x300) points at
struct UmbraProxy {
    Umbra::ReferenceCount* p0;
    Umbra::ReferenceCount* p1;
    Umbra::ReferenceCount* p2;
};

namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void DestroyPlayer(FacialAnimationPlayer* player);
    static FacialAnimationManager* Get();
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08();
    virtual void UnregisterObject(void* object);
    void ReleaseLightState(void* lightState);
    static GraphicsStructuresManager* Get();
};
}

// The bases' destructors are empty and inline here (the exe stores each base vftable, no call).
inline Graphics::IAnimatable::~IAnimatable() {}
inline Graphics::IRenderable::~IRenderable() {}
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
inline FacialAnimation::IFaceAnimatable::~IFaceAnimatable() {}

// FUNCTION: 0x0054F230
GraphicsStructures::Object::~Object()
{
    if (scene) {
        scene->RemoveObject(static_cast<Graphics::IBaseObject*>(this), 0);
        scene = 0;
    }
    UmbraProxy* p = (UmbraProxy*)umbraProxy;
    if (p) {
        if (p->p0) {
            operator delete(p->p0->getUserPointer());
            p->p0->release();
        }
        if (p->p2) {
            p->p2->release();
        }
        if (p->p1) {
            operator delete(p->p1->getUserPointer());
            p->p1->release();
        }
        operator delete(p);
    }
    umbraProxy = 0;
    if (animationTask) {
        delete animationTask;
        animationTask = 0;
    }
    if (boundsBox) {
        if (boundsBox->GetScene()) {
            boundsBox->GetScene()->RemoveObject(static_cast<Graphics::IBaseObject*>(boundsBox), 0);
            boundsBox->SetScene(0);
        }
        delete boundsBox;
        boundsBox = 0;
    }
    if (unk254) {
        delete (UnnamedVirtualAt254*)unk254;
        unk254 = 0;
    }
    if (triggerSubObject) {
        delete triggerSubObject;
        triggerSubObject = 0;
    }
    ReleaseDependencies();
    ReleaseDependentsOfObject();
    RemoteMaterial* material = remoteMaterial;
    if (material) {
        delete material;
        remoteMaterial = 0;
    }
    CrustHookMap* crust = crustMap;
    if (crust) {
        crust->Tidy();
        operator delete(crust);
        crustMap = 0;
    }
    if (physicsObject) {
        delete physicsObject;
        physicsObject = 0;
    }
    if (rootNode) {
        delete rootNode;
        rootNode = 0;
    }
    blueprint = (ObjectBlueprint*)0;
    ClearAnimationArrays();
    animationTrees.DeleteAll(false);
    if (facialAnimationPlayer) {
        FacialAnimation::FacialAnimationManager* m = FacialAnimation::FacialAnimationManager::Get();
        m->DestroyPlayer(facialAnimationPlayer);
        facialAnimationPlayer = 0;
    }
    if (lightState) {
        GraphicsStructuresManager::Get()->ReleaseLightState(lightState);
        lightState = 0;
    }
    GraphicsStructuresManager* g = Stub::GraphicsStructuresManager_Get_0x555810();
    g->UnregisterObject(static_cast<Graphics::IBaseObject*>(this));
}
