#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
// Candidate for 0x0067FB20 CCArea::DestroyMobileObject.

#include "CGameObject.h"  // verified class header (tools/adopt.py)


class CClientExoApp {
public:
    CGameObject* GetGameObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;


class CCArea {
public:
    int pad0[0x680 / 4];
    ECBase::ECDynArray<unsigned int> mobileObjectIds;
    void DestroyMobileObject(unsigned int id);
};

// FUNCTION: 0x0067FB20
void CCArea::DestroyMobileObject(unsigned int id)
{
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj) {
        delete obj;
    }
    if (mobileObjectIds.VectorContains(id)) {
        mobileObjectIds.RemoveValue(id);
    }
}
