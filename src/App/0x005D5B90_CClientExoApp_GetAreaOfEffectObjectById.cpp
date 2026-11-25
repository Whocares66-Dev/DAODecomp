// Candidate for 0x005D5B90 CClientExoApp::GetAreaOfEffectObjectById. Check: python tools/daocheck.py <this file>

#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

extern bool DAT_00B59409;
extern unsigned char DAT_00B59401;


// FUNCTION: 0x005D5B90
void* CClientExoApp::GetAreaOfEffectObjectById(unsigned int id)
{
    CGameObject* obj = 0;
    bool r = objectArray->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59401) {
        return (void*)(obj->vf0C());
    }
    return (void*)(0);
}
