// Candidate for 0x005D5910 CClientExoApp::GetModuleById.

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
extern char DAT_00b59409;
extern char DAT_00b593fa;

class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, int* out);
};

#include "CClientExoApp.h"

// FUNCTION: 0x005D5910
CCModule* CClientExoApp::GetModuleById(unsigned int id)
{
    CGameObject* obj = 0;
    char r = objectArray->GetGameObject(id, (int*)&obj);
    if (r == DAT_00b59409) {
        if (obj != 0 && (char)obj->objectType == DAT_00b593fa) {
            return (CCModule*)(obj->vf1C());
        }
    }
    return (CCModule*)(0);
}
