#include "CCArea.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CGameObject.h"

// FUNCTION: 0x0067AE90
CCObject* CCArea::GetCCObjectById(unsigned int objectId)
{
    g_clientExoApp->objectArray->GetGameObject(objectId, reinterpret_cast<int*>(&objectId));
    if (objectId != 0) {
        return reinterpret_cast<CCObject*>(reinterpret_cast<CGameObject*>(objectId)->vf18());
    }
    return 0;
}
