#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CCModule;

class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

#include "CClientExoApp.h"


// FUNCTION: 0x005D4FC0
CCModule* CClientExoApp::GetModule()
{
    CGameObject* obj = 0;
    if (objectArray) {
        objectArray->GetGameObject(moduleId, &obj);
        if (obj != 0) {
            return reinterpret_cast<CCModule*>(obj->vf1C());
        }
    }
    return 0;
}
