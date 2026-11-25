#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
// Candidate for 0x0067FB20 CCArea::DestroyMobileObject.

#include "CGameObject.h"  // verified class header (tools/adopt.py)


class CClientExoApp {
public:
    CGameObject* GetGameObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;


#include "CCArea.h"


// FUNCTION: 0x0067FB20
void CCArea::DestroyMobileObject(unsigned int id)
{
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj) {
        delete obj;
    }
    if (creatures.VectorContains(id)) {
        creatures.RemoveValue(id);
    }
}
