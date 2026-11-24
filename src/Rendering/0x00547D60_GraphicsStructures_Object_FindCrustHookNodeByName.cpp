#include "ECBase/ECString.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeCrust.h"

namespace GraphicsStructures {
typedef ECBase::ECDynArray<ObjectNodeCrust*> CrustNodes;

class CrustHookMap {
public:
    void** FindSlot(unsigned int hookId);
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
