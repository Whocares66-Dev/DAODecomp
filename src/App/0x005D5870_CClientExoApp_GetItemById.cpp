// Candidate for 0x005D5870 CClientExoApp::GetItemById.

extern char DAT_00B59409;
extern char DAT_00B593FD;

class GameObject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void* vfunc5();
    char pad0[0x14 - 0x04];
    unsigned char objectType;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, GameObject** out);
};

#include "CClientExoApp.h"

// FUNCTION: 0x005D5870
CCItem* CClientExoApp::GetItemById(unsigned int id)
{
    GameObject* obj = 0;
    char found = objectArray->GetGameObject(id, &obj);
    if (found == DAT_00B59409 && obj != 0 && (char)obj->objectType == DAT_00B593FD) {
        return (CCItem*)(obj->vfunc5());
    }
    return (CCItem*)(0);
}
