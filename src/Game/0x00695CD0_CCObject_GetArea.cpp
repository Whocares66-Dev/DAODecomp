// Candidate for 0x00695CD0 CCObject::GetArea.

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)


class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

class CClientExoApp_data {
public:
    int pad0[0x33];
    CGameObjectArray* stubObject;
};

class CClientExoApp {
public:
    int pad0[0x33];
    CGameObjectArray* stubObject;
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int pad0[0x95];
    unsigned int areaId;
    int GetArea();
};

// FUNCTION: 0x00695CD0
int CCObject::GetArea()
{
    CGameObject* obj = 0;
    CGameObjectArray* arr = g_clientExoApp->stubObject;
    if (arr != 0) {
        arr->GetGameObject(areaId, &obj);
        if (obj != 0) {
            return obj->vf08();
        }
    }
    return 0;
}
