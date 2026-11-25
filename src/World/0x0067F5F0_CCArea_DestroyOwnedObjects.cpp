#include "CCArea.h"

// FUNCTION: 0x0067F5F0
void CCArea::DestroyOwnedObjects()
{
    while (ownedObjects.size() != 0) {
        CGameObject* obj = (CGameObject*)*ownedObjects.GetOrDefault(0);
        ownedObjects.RemoveAt(0);
        delete obj;
    }
}
