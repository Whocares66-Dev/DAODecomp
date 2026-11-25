#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class OnlineFeatures;

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class OnlineFeatures {
public:
    void SendOnlineTelemetry(int a, int b, ECBase::ECString* s, int c);
};

class ScriptCommand {
public:
    int SENDTELEMTRY(int, int);
};

// FUNCTION: 0x00652170
int ScriptCommand::SENDTELEMTRY(int, int)
{
    ECBase::ECString s;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (EclipseGame::Get() != 0)
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, &s, 0);
    return 0;
}
