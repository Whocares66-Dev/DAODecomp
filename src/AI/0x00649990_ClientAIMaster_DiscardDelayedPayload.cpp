#include "CVirtualMachine.h"
#include "ClientAIMaster.h"

extern CVirtualMachine* g_VirtualMachine;


// FUNCTION: 0x00649990
void ClientAIMaster::DiscardDelayedPayload(int kind, void* payload)
{
    if (payload) {
        switch (kind) {
        case 1:
            g_VirtualMachine->DeleteScript((CVirtualMachineScript *)(payload));
            break;
        }
    }
}
