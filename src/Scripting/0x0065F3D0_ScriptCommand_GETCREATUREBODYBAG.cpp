#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushObject(int value);
};

class CClientExoApp {
public:
    void* GetCreatureById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATUREBODYBAG(int, int);
};

// FUNCTION: 0x0065F3D0
int ScriptCommand::GETCREATUREBODYBAG(int, int)
{
    int objectId;
    int body = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    void* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
        body = *(int*)((char*)creature + 0x790);
    if (g_pVirtualMachine->StackPushObject(body) != 0)
        return 0;
    return -638;
}
