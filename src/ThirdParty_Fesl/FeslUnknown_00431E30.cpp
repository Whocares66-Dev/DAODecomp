#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431E30.h"

// Dispatches slot 20 to the active connection listeners.
// FUNCTION: 0x00433470
void Fesl::FeslUnknown_00431E30::FUN_00433470()
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    FeslUnknown_00433210 *listeners = owner->overrideListeners;
    if (!listeners)
        listeners = &owner->listeners;
    listeners->FUN_00433210(&ConnectionListener::vf50);
}
