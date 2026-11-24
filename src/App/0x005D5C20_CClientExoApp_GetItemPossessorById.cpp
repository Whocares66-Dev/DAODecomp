// Candidate for 0x005D5C20 CClientExoApp::GetItemPossessorById. Check: python tools/daocheck.py <this file>

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, CGameObject** out);
};

extern char DAT_00B59409;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    void* GetItemPossessorById(unsigned int id);
};

// FUNCTION: 0x005D5C20
void* CClientExoApp::GetItemPossessorById(unsigned int id)
{
    CGameObject* obj = 0;
    char r = stubObject->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0) {
        return obj->GetItemContainer();
    }
    return 0;
}
