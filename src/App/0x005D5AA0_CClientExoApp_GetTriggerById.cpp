// Candidate for 0x005D5AA0 CClientExoApp::GetTriggerById.

extern bool DAT_00B593FE;
extern bool DAT_00B59409;

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void* vf28();
    char pad0[0x14 - 0x04];
    unsigned char objectType;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, GameObject** out);
};

#include "CClientExoApp.h"

// FUNCTION: 0x005D5AA0
CCTrigger* CClientExoApp::GetTriggerById(unsigned int id)
{
    GameObject* obj = 0;
    bool r = objectArray->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FE) {
        return (CCTrigger*)(obj->vf28());
    }
    return (CCTrigger*)(0);
}
