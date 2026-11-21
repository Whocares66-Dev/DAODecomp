#include "ItemMove.h"  // verified class header (tools/adopt.py)
class CDataArrays {
public:
    int GetObject(unsigned int index);
    int GetFlag(unsigned int index);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CClientExoApp {
public:
    void *GetItemById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;



class ItemPossessor {
public:
    void *MoveItemIn(void *out, void *item);
};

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
    CDataArrays *arrays = sa->arrays;
    unsigned int id = arrays->GetObject(0);
    arrays->GetFlag(0);
    void *item = g_clientExoApp->GetItemById(id);
    if (owner != 0) {
        CCObject *o = (CCObject *)owner;
        if (o->ForScript_IsDead() != 1 && item != 0) {
            int raw[0x18];
            ItemPossessor *p = o->GetPossessor();
            if (p != 0) {
                p->MoveItemIn(raw, item);
                ((ItemMove *)raw)->~ItemMove();
            }
            return 1;
        }
    }
    return -3;
}
