#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CItemPossessor {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual int unk0C(ECBase::ECString* tag);
};

class CClientExoApp {
public:
    CItemPossessor* GetItemPossessorById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCOMMANDFLOAT(int, int);
    int COUNTITEMSBYTAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666210
int ScriptCommand::COUNTITEMSBYTAG(int, int)
{
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    ECBase::ECString tag;
    value = 0;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    CItemPossessor* p = g_clientExoApp->GetItemPossessorById(id);
    if (p != 0)
        value = p->unk0C(&tag);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
