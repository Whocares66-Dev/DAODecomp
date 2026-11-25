class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4();
    unsigned char pad0[0x10];
    unsigned char type;
};

extern unsigned char DAT_00B59409;
extern unsigned char DAT_00B593FC;

#include "CClientExoApp.h"

// FUNCTION: 0x005D58C0
CCCreature* CClientExoApp::GetCreatureById(unsigned int id)
{
    GameObject* obj = 0;
    bool r = objectArray->GetGameObject(id, (int*)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->type == DAT_00B593FC) {
        return (CCCreature*)(obj->vf4());
    }
    return (CCCreature*)(0);
}
