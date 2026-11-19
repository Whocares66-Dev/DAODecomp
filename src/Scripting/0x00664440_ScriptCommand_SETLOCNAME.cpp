#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char data[0x1c];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETLOCNAME(int, int);
};

// FUNCTION: 0x00664440
int ScriptCommand::SETLOCNAME(int, int)
{
    unsigned int objectId = 0xffffffff;
    int stringId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&stringId) == 0)
        return -639;
    void* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    LocString s(stringId);
    typedef void (__thiscall *SetFn)(void*, LocString*);
    ((SetFn)((*(void***)obj)[76]))(obj, &s);
    return 0;
}
