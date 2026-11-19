class MessageRegistry {
public:
    static void* Get();
};

class CCPlaceable {
public:
    void RegisterHandler_DisplayFloatyMessage();
    void RegisterHandler_InventoryClosedMessage();
    void RegisterHandler_AcquireItemMessage();
    void RegisterMessageHandlers();
};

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
