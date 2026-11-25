// Candidate for 0x005D5C20 CClientExoApp::GetItemPossessorById. Check: python tools/daocheck.py <this file>

#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, CGameObject** out);
};

extern char DAT_00B59409;


// FUNCTION: 0x005D5C20
ItemPossessor* CClientExoApp::GetItemPossessorById(unsigned int id)
{
    CGameObject* obj = 0;
    char r = objectArray->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0) {
        return (ItemPossessor*)(obj->GetItemContainer());
    }
    return (ItemPossessor*)(0);
}
