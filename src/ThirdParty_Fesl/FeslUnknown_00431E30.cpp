// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ConnectionListener.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/FeslUnknown_00431E30.h"

// Dispatches slot 20 to the active connection listeners.
// FUNCTION: 0x00433470
void Fesl::FeslUnknown_00431E30::FUN_00433470()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    ListenerList *listeners = owner->overrideListeners;
    if (!listeners)
        listeners = &owner->listeners;
    listeners->FUN_00433210(&ConnectionListener::vf50);
}
