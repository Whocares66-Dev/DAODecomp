#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Dependency.h"

class CoreVectorRemove {
public:
    template<class T> void VectorRemoveValue(T value);
};

// FUNCTION: 0x0054A1A0
bool GraphicsStructures::Object::DetachFromNode(ObjectNode* node)
{
    if (node)
        node->owner->UnbindEmittersFromPhysics(static_cast<Graphics::IBaseObject*>(this));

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

