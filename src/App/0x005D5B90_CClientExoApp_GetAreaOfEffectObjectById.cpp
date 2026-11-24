// Candidate for 0x005D5B90 CClientExoApp::GetAreaOfEffectObjectById. Check: python tools/daocheck.py <this file>

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

extern bool DAT_00B59409;
extern unsigned char DAT_00B59401;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    int GetAreaOfEffectObjectById(unsigned int id);
};

// FUNCTION: 0x005D5B90
int CClientExoApp::GetAreaOfEffectObjectById(unsigned int id)
{
    CGameObject* obj = 0;
    bool r = stubObject->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59401) {
        return obj->vf0C();
    }
    return 0;
}
