#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class OnlineFeatures {
public:
    unsigned char HasAchievementByIndex(unsigned int index);
    unsigned char HasAchievementByName(std::wstring* name);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ScriptCommand {
public:
    int GetHasAchievement(int cmd, int argc);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651CF0
int ScriptCommand::GetHasAchievement(int cmd, int argc)
{
    bool found = false;
    std::wstring name;
    int idx;
    if (cmd == 0x275) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
        if (EclipseGame::Get() != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(&name) != 0)
                found = true;
        }
    }
    else if (cmd == 0x25b) {
        if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
            return -639;
        if (EclipseGame::Get() != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(idx) != 0)
                found = true;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(found) == 0)
        return -638;
    return 0;
}
