#include "MapObject.h"
#include "CClientExoApp.h"
#include "CCModule.h"

class CGameObjectArray {
public:
    bool RemoveObject(unsigned int id);
};

#pragma inline_depth(2)
// FUNCTION: 0x007C74D0
MapObject::~MapObject()
{
    int iVar1 = this->CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(tag.GetValueAddress(), iVar1);
    CGameObjectArray* arr = g_clientExoApp->objectArray;
    arr->RemoveObject(this->CGameObject_data.Get());
    locations.GetValueAddress()->DeleteAllVirtual(0);
    travelPathBeforeRandomEncounter.GetValueAddress()->DestroyAll(0);
    travelPathAfterRandomEncounter.GetValueAddress()->DestroyAll(0);
}
