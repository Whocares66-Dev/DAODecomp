#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class OnlineFeatures {
public:
    class Achievement {
    public:
        ~Achievement() throw();
    };
    void* GetAchievement(void* out, int index);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ScriptCommand {
public:
    int GETACHIEVEMENTCOUNT(int, int);
};

struct AchievementBuffer {
    char data[0x114];
    int count;
    char tail[12];
};

// FUNCTION: 0x00666810
int ScriptCommand::GETACHIEVEMENTCOUNT(int, int)
{
    int index;
    AchievementBuffer ach;
    int result = -1;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
        EclipseGame::Get()->GetOnlineFeatures()->GetAchievement(&ach, index);
        result = ach.count;
        ((OnlineFeatures::Achievement*)&ach)->~Achievement();
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
