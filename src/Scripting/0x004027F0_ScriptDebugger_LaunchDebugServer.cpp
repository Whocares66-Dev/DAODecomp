#include "ECBase/ECString.h"


class EngineServices {
public:
    static EngineServices* Get();
    void LaunchProcess(ECBase::ECString* path, ECBase::ECString* args, bool wait);
};

class ScriptDebugger {
public:
    static bool LaunchDebugServer();
};

// FUNCTION: 0x004027F0
bool ScriptDebugger::LaunchDebugServer()
{
    ECBase::ECString args;
    ECBase::ECString path(L"utils/DebugServer.exe");
    EngineServices::Get()->LaunchProcess(&path, &args, false);
    return true;
}
