// These headers each carry a partial declaration of the owning Object.
#define Object NodeOwner
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef Object

#define Object DependencyOwner
#define wstring DependencyWideString
#include "GraphicsStructures/Dependency.h"
#undef wstring
#undef Object
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Physics/ISimulatable.h"
#include "FacialAnimation/IFaceAnimatable.h"

namespace GraphicsStructures {
class Dependency;
class Object;
class ObjectNode;
}

namespace Graphics {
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
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void UnbindEmittersFromPhysics(IBaseObject* object);
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual bool DetachFromNode(GraphicsStructures::ObjectNode* node);
};
}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject,
               public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    virtual bool DetachFromNode(ObjectNode* node);
    int pad14[(0x1f8 - 0x14) / 4];
    ECBase::ECDynArray<Dependency*> dependencies;
};
}

class CoreVectorRemove {
public:
    template<class T> void VectorRemoveValue(T value);
};

// FUNCTION: 0x0054A1A0
bool GraphicsStructures::Object::DetachFromNode(ObjectNode* node)
{
    if (node)
        reinterpret_cast<Object*>(node->owner)->UnbindEmittersFromPhysics(this);

    ECBase::ECDynArray<Dependency*>& deps = dependencies;
    bool found = false;
    unsigned count = deps.size();
    unsigned i = 0;
    Dependency* dep = 0;
    Dependency* removeKey = 0;

    if (i < count) {
        bool stoppedOnMatch = false;
        do {
            if (found) {
                stoppedOnMatch = true;
                break;
            }
            dep = deps[i];
            found = dep->IsBoundToNode(node);
        } while (++i < count);

        if (!stoppedOnMatch) {
            removeKey = dep;
            if (!found)
                goto done;
        } else {
            removeKey = dep;
        }

        // ObjectAttachDependency implements slot 0x20 without a stack argument.
        typedef void (__thiscall *DetachedCallback)(Dependency*);
        (*reinterpret_cast<DetachedCallback**>(dep))[0x20 / sizeof(void*)](dep);
        dep->Detach();
        reinterpret_cast<CoreVectorRemove*>(&deps)->VectorRemoveValue<void*>(&removeKey);
        delete dep;
    }
done:
    return found;
}

