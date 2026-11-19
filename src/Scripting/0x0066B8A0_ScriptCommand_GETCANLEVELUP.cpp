#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetCreatureById(int id);
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    unsigned char GetByte_0xC();
};

class ScriptCommand {
public:
    int GETCANLEVELUP(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066B8A0
int ScriptCommand::GETCANLEVELUP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -638;
    int value = 0;
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        unsigned char b = ((Stub*)(creature + 0xb84))->GetByte_0xC();
        value = b;
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -639;
}
