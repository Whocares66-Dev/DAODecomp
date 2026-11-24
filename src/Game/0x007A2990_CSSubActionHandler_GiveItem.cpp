#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "ItemMove.h"
#ifdef GetObject
#undef GetObject
#endif

// Supply the missing nonvirtual accessor declaration without replacing the
// verified CDataArrays definition or changing its layout.
#pragma push_macro("GetFlag")
#define GetFlag GetObject(unsigned int index); int GetFlag
#include "SubAction.h"  // verified class header (tools/adopt.py)
#pragma pop_macro("GetFlag")

class GameObject {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual int v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual ItemPossessor *GetPossessor();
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

class CClientExoApp {
public:
    void *GetItemById(unsigned int id);
    GameObject *GetGameObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CSSubActionHandler {
public:
    int pad0[0x13];
    int GiveItem(void *subAction, void *owner);
};

// FUNCTION: 0x007A2990
int CSSubActionHandler::GiveItem(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    unsigned int id = arrays->GetObject(0);
    unsigned int gid = arrays->GetObject(1);
    arrays->GetFlag(0);
    void *item = g_clientExoApp->GetItemById(id);
    GameObject *go = g_clientExoApp->GetGameObjectById(gid);
    if (go != 0) {
        if (go->v18() != 0 && owner != 0) {
            CCObject *o = (CCObject *)owner;
            if (o->ForScript_IsDead() != 1 && item != 0) {
                __declspec(align(16)) int raw[0x18];
                ItemPossessor *p = go->GetPossessor();
                if (p != 0) {
                    // Express the MSVC hidden return-buffer argument explicitly.
                    typedef void* (ItemPossessor::*MoveIntoBuffer)(void*, void*);
                    (p->*reinterpret_cast<MoveIntoBuffer>(&ItemPossessor::MoveItemIn))(raw, item);
                    ((ItemMove *)raw)->~ItemMove();
                }
                return 1;
            }
        }
    }
    return -3;
}
