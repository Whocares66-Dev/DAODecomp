#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray() : std::vector<T>(0) {}
    ECDynArray& operator=(const ECDynArray* other);
};
}

class ScriptArray {
public:
    int pad[2];
    ScriptArray(void* objectVector);
    ~ScriptArray();
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushArray(ScriptArray* a);
};

extern CVirtualMachine* g_VirtualMachine;

class CCParty {
public:
    char pad0[0x234];
    ECBase::ECDynArray<void*> activePartyIds;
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

class ClientScriptCommand {
public:
    int GETPARTYLIST(int commandId, int argumentCount);
};

// FUNCTION: 0x006DAA60
int ClientScriptCommand::GETPARTYLIST(int commandId, int argumentCount)
{
    void* popped;
    if (g_VirtualMachine->StackPopObject(&popped) == 0)
        return -0x27f;
    ECBase::ECDynArray<void*> ids;
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        CCParty* party = player->party;
        if (party != 0)
            ids = &party->activePartyIds;
    }
    ScriptArray* p = new ScriptArray(&ids);
    if (g_VirtualMachine->StackPushArray(p) == 0)
        return -0x27e;
    delete p;
    return 0;
}
