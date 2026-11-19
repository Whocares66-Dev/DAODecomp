#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushString(std::wstring* s);
};

class CClientExoApp {
public:
    int GetPlaceableById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEKEYTAG(int, int);
};

// FUNCTION: 0x0065F0E0
int ScriptCommand::GETPLACEABLEKEYTAG(int, int)
{
    std::wstring s;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        s = *(std::wstring*)((char*)p + 0x574);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
