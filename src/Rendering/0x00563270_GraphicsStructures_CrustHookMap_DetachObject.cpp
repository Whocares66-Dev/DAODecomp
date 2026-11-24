#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x00563270
void GraphicsStructures::CrustHookMap::DetachObject(Object* childObject)
{
    if (followedObject) {
        if (followedObject == childObject) {
            Hooks::Iterator it;
            hooks.Begin(it);
            if (it.valid) {
                do {
                    unsigned int key = hooks.Key(it);
                    NodeList* list = hooks.FindValue(key);
                    unsigned int count = list->size();
                    for (unsigned int i = 0; i < count; ++i) {
                        ObjectNodeCrust* node = (*list)[i];
                        Dependency* dep = reinterpret_cast<Dependency*>(node->GetAttachDependency());
                        if (dep) {
                            if (dep->targetNode)
                                followedObject->RemoveDependent(dep);
                            node->DeleteAttachDependency();
                        }
                    }
                    hooks.Next(it);
                } while (it.valid);
            }
        }
        followedObject = 0;
    }
}
