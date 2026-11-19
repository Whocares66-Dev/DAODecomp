#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETOBJECTVISIBILITY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7BE0
int ClientScriptCommand::GETOBJECTVISIBILITY(int commandId, int argumentCount)
{
    void* obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    void* o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        visible = ((unsigned char (__thiscall*)(void*))(*(void***)o)[0x138 / 4])(o);
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : -0x27e;
}
