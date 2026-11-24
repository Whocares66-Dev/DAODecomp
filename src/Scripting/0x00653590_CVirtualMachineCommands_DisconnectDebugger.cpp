#include <CNetLayer.h>

class CClientExoApp {
public:
    int pad0[0xc8 / 4];
    CNetLayer* netLayer;
};

extern CClientExoApp* g_clientExoApp;

class EclipseGame {
public:
    static EclipseGame* Get();
};

#include "Stub.h"

class CVirtualMachineCommands {
public:
    int pad0[3];
    void** commandTable;
    void DisconnectDebugger();
};

// FUNCTION: 0x00653590
void CVirtualMachineCommands::DisconnectDebugger()
{
    g_clientExoApp->netLayer->CloseTcpSocket(0);
    ((Stub*)EclipseGame::Get())->NoOp();
}
