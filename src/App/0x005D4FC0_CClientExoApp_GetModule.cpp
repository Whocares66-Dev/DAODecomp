#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CCModule;

class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    char pad1[0x2b8 - 0xd0];
    unsigned int moduleId;

    CCModule* GetModule();
};

// FUNCTION: 0x005D4FC0
CCModule* CClientExoApp::GetModule()
{
    CGameObject* obj = 0;
    if (stubObject) {
        stubObject->GetGameObject(moduleId, &obj);
        if (obj != 0) {
            return reinterpret_cast<CCModule*>(obj->vf1C());
        }
    }
    return 0;
}
