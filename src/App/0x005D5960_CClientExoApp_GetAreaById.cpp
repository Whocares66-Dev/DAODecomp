extern unsigned char DAT_00B59409;
extern unsigned char DAT_00B593FB;

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual unsigned vf2();
    char pad4[0x10];
    unsigned char objType;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, GameObject** out);
};

#include "CClientExoApp.h"

// FUNCTION: 0x005D5960
CCArea* CClientExoApp::GetAreaById(unsigned int id)
{
    GameObject* obj = 0;
    unsigned char r = objectArray->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objType == DAT_00B593FB) {
        return (CCArea*)(obj->vf2());
    }
    return (CCArea*)(0);
}
