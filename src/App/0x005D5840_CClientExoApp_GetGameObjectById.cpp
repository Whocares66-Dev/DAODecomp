// Candidate for 0x005D5840 CClientExoApp::GetGameObjectById.

extern char DAT_00B59409;

class CGameObjectArray {
public:
    char GetGameObject(int id, unsigned int* out);
};

#include "CClientExoApp.h"

// FUNCTION: 0x005D5840
CGameObject* CClientExoApp::GetGameObjectById(unsigned int id)
{
    unsigned int obj = 0;
    unsigned char r = objectArray->GetGameObject(id, &obj);
    unsigned char d = r - DAT_00B59409;
    return (CGameObject*)(d ? 0 : obj);
}
