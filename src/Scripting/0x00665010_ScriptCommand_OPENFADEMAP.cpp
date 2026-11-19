#include <windows.h>

class ScriptBackend {
public:
    void ForScript_OpenFadeMap();
};

class CClientExoApp {
public:
    ScriptBackend* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int OPENFADEMAP(int, int);
};

// FUNCTION: 0x00665010
int ScriptCommand::OPENFADEMAP(int, int)
{
    ScriptBackend* backend = g_clientExoApp->GetWorldMap();
    if (backend != 0) {
        backend->ForScript_OpenFadeMap();
    }
    return 0;
}
