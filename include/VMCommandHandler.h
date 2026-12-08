#pragma once

#include <string.h>

// The VM command tables (CVirtualMachineCommands, CClientVirtualMachineCommands) store a single VC8
// member-function address per entry: each handler is called through the table as thiscall
// (this, commandId, argumentCount).
template <class Handler> static __forceinline void *HandlerAddress(Handler handler)
{
    void *address;
    memcpy(&address, &handler, sizeof(address));
    return address;
}
