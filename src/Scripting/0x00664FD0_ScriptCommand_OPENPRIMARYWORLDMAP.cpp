#include <windows.h>

class CClientExoApp {
public:
    void* GetWorldMap();
};

class ScriptBackend {
public:
    void ForScript_OpenPrimaryWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int OPENPRIMARYWORLDMAP(int, int);
};

// FUNCTION: 0x00664FD0
int ScriptCommand::OPENPRIMARYWORLDMAP(int, int)
{
    void* w = g_clientExoApp->GetWorldMap();
    if (w != 0) {
        ((ScriptBackend*)w)->ForScript_OpenPrimaryWorldMap();
    }
    return 0;
}
