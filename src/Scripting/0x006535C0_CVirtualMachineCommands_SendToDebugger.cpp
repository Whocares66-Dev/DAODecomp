// Candidate for 0x006535C0 CVirtualMachineCommands::SendToDebugger. Check: python tools/daocheck.py <this file>

#include <CNetLayer.h>

#include "CClientExoApp.h"



class CVirtualMachineCommands {
public:
    virtual int SendToDebugger(void* buffer, int length);
};

// FUNCTION: 0x006535C0
int CVirtualMachineCommands::SendToDebugger(void* buffer, int length)
{
    return g_clientExoApp->netLayer->SendTcpSocket(0, buffer, length);
}
