#include <CNetLayer.h>

#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "CVirtualMachineCommands.h"

extern CClientExoApp* g_clientExoApp;


#include "Stub.h"


// FUNCTION: 0x00653590
void CVirtualMachineCommands::DisconnectDebugger()
{
    g_clientExoApp->netLayer->CloseTcpSocket(0);
    ((Stub*)EclipseGame::Get())->NoOp();
}
