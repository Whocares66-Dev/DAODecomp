#include <CNetLayer.h>

#include "CClientExoApp.h"



#include "EclipseGame.h"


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
