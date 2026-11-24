#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class OnlineFeatures {
public:
    void ForScript_UpdateOnlineStatistic(std::wstring a, int b, int c, float d, std::wstring e);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ScriptCommand {
public:
    int UPDATESTAT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651EC0
int ScriptCommand::UPDATESTAT(int, int)
{
    std::wstring s1;
    std::wstring s2;
    float f = 0.0f;
    int i1;
    int i2;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_UpdateOnlineStatistic(s1, i1, i2, f, s2);
    }
    return 0;
}
