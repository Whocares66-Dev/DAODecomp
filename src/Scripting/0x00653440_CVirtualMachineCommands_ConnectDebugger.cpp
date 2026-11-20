// Candidate for 0x00653440 CVirtualMachineCommands::ConnectDebugger.
#include <CNetLayer.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int size;
    int capacity;
    int pad;
    wstring(const char* text);
    ~wstring();
};
}

class CClientExoApp {
public:
    char pad0[0xc8];
    CNetLayer* netLayer;
};

extern CClientExoApp* g_clientExoApp;

class ScriptDebugger {
public:
    bool LaunchDebugServer();
};

class EclipseGame : public ScriptDebugger {
public:
    static EclipseGame* Get();
    void NoOp();
};

class CVirtualMachineCommands {
public:
    virtual ~CVirtualMachineCommands() throw();
    int selfValid;
    unsigned int selfId;
    void** commandTable;
    int ConnectDebugger();
};

// FUNCTION: 0x00653440
int CVirtualMachineCommands::ConnectDebugger()
{
    std::wstring host("127.0.0.1");
    int result = g_clientExoApp->netLayer->ConnectTcpSocket(0, &host, 0x1402);
    EclipseGame* game = EclipseGame::Get();
    if (result != 0) {
        game->NoOp();
    } else if (game->LaunchDebugServer()) {
        result = g_clientExoApp->netLayer->ConnectTcpSocket(result, &host, 0x1402);
        if (result != 0)
            EclipseGame::Get()->NoOp();
    }
    return result;
}
