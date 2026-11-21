#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class Store {
public:
    void RegisterHandler_BuyItemMessage();
    void RegisterHandler_SellItemMessage();
    void RegisterHandler_OpenStoreMessage();
    void RegisterHandler_CloseStoreMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x007ED7E0
void Store::RegisterMessageHandlers()
{
    Store* self = (Store*)MessageRegistry::Get();
    self->RegisterHandler_BuyItemMessage();
    self = (Store*)MessageRegistry::Get();
    self->RegisterHandler_SellItemMessage();
    self = (Store*)MessageRegistry::Get();
    self->RegisterHandler_OpenStoreMessage();
    self = (Store*)MessageRegistry::Get();
    self->RegisterHandler_CloseStoreMessage();
}
