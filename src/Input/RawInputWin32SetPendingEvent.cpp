#include "PCH/CorePCH.h"
#include "ECInput/RawInputWin32.h"
#include "ECInput/Event.h"

// FUNCTION: 0x00413840
void ECInput::RawInputWin32::SetPendingEvent(Event event)
{
    pendingEvent = event;
    pendingEventSet = true;
}
