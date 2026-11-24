// Candidate for 0x005D5910 CClientExoApp::GetModuleById.

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
extern char DAT_00b59409;
extern char DAT_00b593fa;

class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    unsigned int GetModuleById(unsigned int id);
};

// FUNCTION: 0x005D5910
unsigned int CClientExoApp::GetModuleById(unsigned int id)
{
    CGameObject* obj = 0;
    char r = stubObject->GetGameObject(id, (int*)&obj);
    if (r == DAT_00b59409) {
        if (obj != 0 && (char)obj->objectType == DAT_00b593fa) {
            return obj->vf1C();
        }
    }
    return 0;
}
