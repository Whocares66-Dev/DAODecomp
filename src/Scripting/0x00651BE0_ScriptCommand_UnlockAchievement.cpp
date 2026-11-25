#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class OnlineFeatures {
public:
    unsigned char UnlockAchievementByName(ECBase::ECString* name);
    unsigned char UnlockAchievementByIndex(unsigned int index);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ScriptCommand {
public:
    int UnlockAchievement(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651BE0
int ScriptCommand::UnlockAchievement(int id, int)
{
    ECBase::ECString name;
    int index;
    if (id == 0x27e) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByName(&name);
    }
    else if (id == 0x268) {
        if (g_pVirtualMachine->StackPopInteger(&index) == 0)
            return -639;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByIndex(index);
    }
    return 0;
}
