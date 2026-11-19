#include <windows.h>

class CClientExoApp {
public:
    void* GetWorldMap();
};

class ScriptBackend {
public:
    void ForScript_ClosePrimaryWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLOSEPRIMARYWORLDMAP(int, int);
};

// FUNCTION: 0x00664FF0
int ScriptCommand::CLOSEPRIMARYWORLDMAP(int, int)
{
    ScriptBackend* wm = (ScriptBackend*)g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->ForScript_ClosePrimaryWorldMap();
    }
    return 0;
}
