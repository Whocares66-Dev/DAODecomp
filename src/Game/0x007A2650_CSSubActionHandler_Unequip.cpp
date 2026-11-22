// Candidate for 0x007A2650 CSSubActionHandler::Unequip.

#include "ItemMove.h"  // verified class header (tools/adopt.py)
// The shared header does not yet list the object-array accessor. Add its
// declaration to the shared class without replacing its layout or other API.
#define DefineSaveStruct DefineSaveStruct(void* templateSet); unsigned int GetObject(unsigned int index); static unsigned int __cdecl DefineSaveStructUnused
#include "SubAction.h"  // verified class header (tools/adopt.py)
#undef DefineSaveStruct
class CCItem;
class CCCreature;

class CSubActionOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature *GetCreature();
};



class CCCreature {
public:
    char *Unequip(ItemMove *move, CCItem *item);
};

class CClientExoApp {
public:
    CCItem *GetItemById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CSSubActionHandler {
public:
    int Unequip(void *subAction, void *owner);
};

// FUNCTION: 0x007A2650
int CSSubActionHandler::Unequip(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    unsigned int id = sa->data->GetObject(0);
    CSubActionOwner *o = (CSubActionOwner *)owner;
    CCCreature *creature = o->GetCreature();
    if (creature == 0) {
        return -3;
    }
    int dead = ((int (__thiscall *)(CCCreature *))(*(void ***)creature)[0x1d0 / 4])(creature);
    if (dead == 1) {
        return -3;
    }
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item == 0) {
        return -1;
    }
    int moveBuf[0x18];
    ItemMove *move = (ItemMove *)moveBuf;
    char *p = creature->Unequip(move, item);
    char c = *p;
    move->~ItemMove();
    return (c != 0) * 2 - 1;
}
