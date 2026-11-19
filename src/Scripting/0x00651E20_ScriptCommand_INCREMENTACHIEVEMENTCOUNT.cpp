#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    bool ForScript_IncrementAchievementCountByID(int a, int b);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    void* GetOnlineFeatures();
};

class ScriptCommand {
public:
    int INCREMENTACHIEVEMENTCOUNT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651E20
int ScriptCommand::INCREMENTACHIEVEMENTCOUNT(int, int)
{
    int a = 0;
    int r = -1;
    int b = 1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
        r = ((ScriptBackend*)EclipseGame::Get()->GetOnlineFeatures())->ForScript_IncrementAchievementCountByID(a, b);
    }
    if (g_pVirtualMachine->StackPushInteger(r) != 0)
        return 0;
    return -638;
}
