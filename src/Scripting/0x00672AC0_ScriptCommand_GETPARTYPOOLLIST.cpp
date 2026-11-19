#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    vector& operator=(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class ScriptArray {
public:
    int tag;
    int unk4;
    ScriptArray(void* objectVector);
    ~ScriptArray();
};

class CVirtualMachine {
public:
    int StackPushArray(int* param);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCParty {
public:
    char pad0[0x244];
    Stub poolMembers;
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPARTYPOOLLIST(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00672AC0
int ScriptCommand::GETPARTYPOOLLIST(int, int)
{
    std::vector<void*> list(0);
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0) {
        void* other = pl->party->poolMembers.GetAddress_0xC();
        list = other;
    }
    ScriptArray arr(&list);
    if (g_pVirtualMachine->StackPushArray(&arr.tag) == 0)
        return -638;
    return 0;
}
