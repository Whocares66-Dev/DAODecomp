#include <windows.h>

namespace std {
class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* operator=(void* other);
};
}

class ScriptArray {
public:
    int unk0;
    int unk4;
    ScriptArray(void* objectVector);
    ~ScriptArray();
};

class CVirtualMachine {
public:
    int StackPopObject(void** value);
    int StackPushArray(int* param);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCParty {
public:
    int pad[0x234 / 4];
    int activePartyIds[4];
};

class CCPlayer {
public:
    int pad[0x58 / 4];
    CCParty* party;
};

class CClientExoApp {
public:
    int pad[0xd0 / 4];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

void operator_delete(void* p);

class ScriptCommand {
public:
    int GETPARTYLIST(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00672BA0
int ScriptCommand::GETPARTYLIST(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    std::vector vec(0);
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0) {
        CCParty* party = pl->party;
        if (party != 0)
            vec.operator=(&party->activePartyIds);
    }
    ScriptArray* p = new ScriptArray(&vec);
    if (g_pVirtualMachine->StackPushArray((int*)p) == 0)
        return -638;
    if (p != 0) {
        p->~ScriptArray();
        operator_delete(p);
    }
    return 0;
}
