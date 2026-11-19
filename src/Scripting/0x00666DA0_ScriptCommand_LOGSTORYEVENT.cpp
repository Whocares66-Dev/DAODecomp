#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class SaveGame {
public:
    void ForScript_LogStoryEvent(int value, std::wstring* text);
};

class CClientExoApp {
public:
    char pad0[0x14C];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int LOGSTORYEVENT(int, int);
};

// FUNCTION: 0x00666DA0
int ScriptCommand::LOGSTORYEVENT(int, int)
{
    int v = 0;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    if (v > 0)
    {
        if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0)
        {
            std::wstring s(L"");
            SaveGame* sg = g_clientExoApp->saveGame;
            sg->ForScript_LogStoryEvent(v, &s);
        }
    }
    return 0;
}
