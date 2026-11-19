#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class OnlineFeatures {
public:
    void ForScript_GetOnlineStatistic(std::wstring name, int value);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETSTAT(int, int);
};

// FUNCTION: 0x00652050
int ScriptCommand::GETSTAT(int, int)
{
    std::wstring s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
    {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
    {
        return -639;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_GetOnlineStatistic(s, v);
    }
    if (g_pVirtualMachine->StackPushFloat(0.0f) == 0)
        return -638;
    return 0;
}
