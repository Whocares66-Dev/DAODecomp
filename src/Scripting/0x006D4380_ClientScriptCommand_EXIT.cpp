#include "ClientScriptCommand.h"
#include <windows.h>

class EclipseGame {
public:
    static EclipseGame* Get();
    void RequestExit(int exitCode);
    void Shutdown();
};

class CClientExoApp {
public:
    void ReturnToStartMenu(int showCredits);
};

class CVirtualMachine {
public:
    char pad0[0x1758];
    unsigned char flag1758;
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D4380
int ClientScriptCommand::EXIT(int commandId, int argumentCount)
{
    int local_8 = 0;
    int local_4 = 0;
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0)
        return -0x27f;
    if (argumentCount > 1 && g_VirtualMachine->StackPopInteger(&local_4) == 0)
        return -0x27f;
    g_VirtualMachine->flag1758 = 0;
    if (local_8 != 0) {
        g_clientExoApp->ReturnToStartMenu(0);
        return 0;
    }
    EclipseGame::Get()->RequestExit(local_4);
    EclipseGame::Get()->Shutdown();
    return 0;
}
