#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"

// FUNCTION: 0x00547D20
void* GraphicsStructures::Object::FindCrustHookNode(int hookId)
{
    if (crustMap != 0) {
        void** slot = crustMap->FindSlot(hookId);
        CrustHookMap::NodeList* arr = (CrustHookMap::NodeList*)*slot;
        if (arr != 0 && arr->RawFirst() != 0 && (unsigned)(arr->RawLast() - arr->RawFirst()) > 0) {
            void** elem = (void**)arr->At(0);
            return *elem;
        }
    }
    return 0;
}
