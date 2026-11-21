// Candidate for 0x0072A040 GUI::GUIStore::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIStore {
public:
    void RegisterHandler_PartyBackpackChangedMessage();
    void RegisterHandler_StoreChangedMessage();
    void RegisterHandler_SetItemListFilterMessage();
    void RegisterHandler_SetBackpackSortMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x0072A040
void GUI::GUIStore::RegisterMessageHandlers()
{
    GUIStore* self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_PartyBackpackChangedMessage();
    self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_StoreChangedMessage();
    self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_SetItemListFilterMessage();
    self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_SetBackpackSortMessage();
}
