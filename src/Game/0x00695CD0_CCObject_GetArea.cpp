// Candidate for 0x00695CD0 CCObject::GetArea.

#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)


class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

class CClientExoApp_data {
public:
    int pad0[0x33];
    CGameObjectArray* objectArray;
};

#include "CClientExoApp.h"




// FUNCTION: 0x00695CD0
CCArea* CCObject::GetArea()
{
    CGameObject* obj = 0;
    CGameObjectArray* arr = g_clientExoApp->objectArray;
    if (arr != 0) {
        arr->GetGameObject(areaId, &obj);
        if (obj != 0) {
            return (CCArea*)(obj->vf08());
        }
    }
    return (CCArea*)(0);
}
