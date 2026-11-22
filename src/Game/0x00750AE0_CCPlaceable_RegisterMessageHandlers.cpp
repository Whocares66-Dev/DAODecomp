#include <MessageRegistry.h>

// CCPlaceable only forward-declares this namespace; avoid the unrelated
// legacy Messages facade declared by MessageRegistry.h.
#define Messages CCPlaceableMessages
#include <CCPlaceable.h>
#undef Messages

// FUNCTION: 0x00750AE0
void CCPlaceable::RegisterMessageHandlers()
{
    CCPlaceable* self = (CCPlaceable*)MessageRegistry::Get();
    self->RegisterHandler_DisplayFloatyMessage();
    self = (CCPlaceable*)MessageRegistry::Get();
    self->RegisterHandler_InventoryClosedMessage();
    self = (CCPlaceable*)MessageRegistry::Get();
    self->RegisterHandler_AcquireItemMessage();
}
