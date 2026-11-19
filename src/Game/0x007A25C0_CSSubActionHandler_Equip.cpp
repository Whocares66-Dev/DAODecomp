class CCItem;
class CCCreature;

class CDataArrays {
public:
    int GetObject(unsigned int index);
    int GetInteger(unsigned int index);
};

class CClientExoApp {
public:
    CCItem *GetItemById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CCCreature {
public:
    char Equip(CCItem *item, int a, int b);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    int Equip(void *subAction, void *owner);
};

// FUNCTION: 0x007A25C0
int CSSubActionHandler::Equip(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->arrays;
    unsigned int id = arrays->GetObject(0);
    int a = arrays->GetInteger(0);
    int b = arrays->GetInteger(1);
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item == 0) {
        return -3;
    }
    CCCreature *creature = ((CCCreature *(__thiscall *)(void *))(*(void ***)owner)[4])(owner);
    if (creature == 0) {
        return -1;
    }
    int dead = ((int (__thiscall *)(CCCreature *))(*(void ***)creature)[0x1d0 / 4])(creature);
    if (dead == 1) {
        return -1;
    }
    char r = creature->Equip(item, a, b);
    return (r != 0) ? 1 : -1;
}
