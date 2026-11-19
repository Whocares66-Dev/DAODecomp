class MessageRegistry {
public:
    static void* Get();
};

#include <CCPlaceable.h>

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
