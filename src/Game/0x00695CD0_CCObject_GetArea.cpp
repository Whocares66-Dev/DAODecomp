// Candidate for 0x00695CD0 CCObject::GetArea.

#include "CCObject.h"
#include "CClientExoApp.h"
#include "CCArea.h"

// the object array's lookup; its class has no header yet
class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

// FUNCTION: 0x00695CD0
CCArea* CCObject::GetArea()
{
    CGameObject* obj = 0;
    CGameObjectArray* arr = g_clientExoApp->objectArray;
    if (arr != 0) {
        arr->GetGameObject(areaId, &obj);
        if (obj != 0) {
            return (CCArea*)obj->vf08();
        }
    }
    return 0;
}
