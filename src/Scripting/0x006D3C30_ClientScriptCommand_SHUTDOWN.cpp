#include <windows.h>

class CCModule {
public:
    int CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
    void ReturnToStartMenu(int showCredits);
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int SHUTDOWN(int id, int nArgs);
};

// FUNCTION: 0x006D3C30
int ClientScriptCommand::SHUTDOWN(int id, int nArgs)
{
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* module = g_clientExoApp->GetModule();
        if (module->CurrentArea() != 0) {
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
    return 0;
}
