#include <windows.h>
// OPENSTORE consumes the pointer returned by virtual slot 0x50.
#define vf50() *vf50()
#include "CGameObject.h"
#undef vf50
// Supply the default constructors missing from the shared declaration.
#define vf0C() vf0C(); Message()
#define GetName() GetName(); OpenStoreMessage() {}
#include "OpenStoreMessage.h"
#undef GetName
#undef vf0C

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int OPENSTORE(int, int);
};

// FUNCTION: 0x0065A8B0
int ScriptCommand::OPENSTORE(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        char* store = static_cast<char*>(obj->vf50());
        if (store != 0) {
            OpenStoreMessage msg;
            Messages::Send(&msg, store + 0x18);
        }
    }
    return 0;
}






