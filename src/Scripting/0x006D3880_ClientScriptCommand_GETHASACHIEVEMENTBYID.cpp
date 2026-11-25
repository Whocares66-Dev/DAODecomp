#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class OnlineFeatures {
public:
    unsigned char HasAchievementByIndex(unsigned int index);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ClientScriptCommand {
public:
    int GETHASACHIEVEMENTBYID(int id, int nArgs);
};

// FUNCTION: 0x006D3880
int ClientScriptCommand::GETHASACHIEVEMENTBYID(int id, int nArgs)
{
    unsigned char value = 0;
    ECBase::ECString s;
    int arg;
    if (g_VirtualMachine->StackPopInteger(&arg) == 0)
        return -0x27f;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(arg) != 0)
            value = 1;
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}
