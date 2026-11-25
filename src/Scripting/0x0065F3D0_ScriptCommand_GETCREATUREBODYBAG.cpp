#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetCreatureById(int id);
};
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
