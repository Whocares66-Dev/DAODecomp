#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CCArea {
public:
    unsigned char ActivateSoundByTag(std::wstring* tag, bool active);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    void* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ACTIVATE_SOUND_BY_TAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D0C0
int ScriptCommand::ACTIVATE_SOUND_BY_TAG(int, int)
{
    std::wstring tag;
    int flag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    void* obj = g_clientExoApp->GetControlledCreature();
    if (obj != 0)
    {
        typedef void* (__thiscall *GetAreaFn)(void*);
        CCArea* area = (CCArea*)((GetAreaFn)(*(void***)obj)[40])(obj);
        if (area != 0)
            area->ActivateSoundByTag(&tag, flag != 0);
    }
    return 0;
}
