// Supplement the shared declaration with its object-array accessor.
#define GetFlag(args) GetFlag(args); int GetObject(args)
#include "SubAction.h"
#undef GetFlag
#include "ItemPossessor.h"
#include "ItemMove.h"
#undef GetObject

class CClientExoApp {
public:
    void *GetItemById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CCObject {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual ItemPossessor *GetPossessor();
    int ForScript_IsDead();
};

class CSSubActionHandler {
public:
    int pad0[0x13];
    int TakeItem(void *subAction, void *owner);
};

// FUNCTION: 0x007A2A50
int CSSubActionHandler::TakeItem(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    unsigned int id = arrays->GetObject(0);
    arrays->GetFlag(0);
    void *item = g_clientExoApp->GetItemById(id);
    if (owner != 0) {
        CCObject *o = (CCObject *)owner;
        if (o->ForScript_IsDead() != 1 && item != 0) {
            ItemPossessor *p = o->GetPossessor();
            if (p != 0) {
                p->MoveItemIn(item);
            }
            return 1;
        }
    }
    return -3;
}
