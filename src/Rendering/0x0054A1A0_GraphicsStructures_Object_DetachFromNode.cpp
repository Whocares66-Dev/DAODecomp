void __cdecl _invalid_parameter_noinfo();
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IMemoryFootprint.h"
#include "Physics/ISimulatable.h"
#include "FacialAnimation/IFaceAnimatable.h"

namespace GraphicsStructures {
class Dependency;
class Object;
class ObjectNode;
}

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};

namespace ECBase {
template<class T> class ECDynArray : public Core {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& at(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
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
class Dependency : public Graphics::IMemoryFootprint {
public:
    virtual ~Dependency();
    virtual void RemoveFromFollower(void* follower) = 0;
    virtual void SetTarget(Object* target);
    virtual void Update(void* context) = 0;
    virtual void vf14();
    virtual void vf18();
    virtual void OnAttached(void* object);
    virtual void OnDetached();
    bool IsBoundToNode(ObjectNode* node);
    void Detach();
};

class ObjectNode {
public:
    int pad0[0x154 / 4];
    Object* owner;
};

class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject,
               public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    virtual bool DetachFromNode(ObjectNode* node);
    int pad14[(0x1f8 - 0x14) / 4];
    ECBase::ECDynArray<Dependency*> dependencies;
};
}

// FUNCTION: 0x0054A1A0
bool GraphicsStructures::Object::DetachFromNode(ObjectNode* node)
{
    if (node)
        node->owner->UnbindEmittersFromPhysics(this);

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

        dep->OnDetached();
        dep->Detach();
        deps.VectorRemoveValue<void*>(&removeKey);
        delete dep;
    }
done:
    return found;
}

