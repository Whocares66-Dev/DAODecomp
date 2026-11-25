#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)




#include "GUI/GUIScene.h"
namespace GUI {


class GUIInventory : public GUI::GUIScene {
public:
    void RegisterHandler_PartyBackpackChangedMessage();
    void RegisterHandler_PartyPlotItemsChangedMessage();
    void RegisterHandler_ContainerChangedMessage();
    void RegisterHandler_SelectedGUICharacterChangedMessage();
    void RegisterHandler_SetItemListFilterMessage();
    void RegisterHandler_ForceInventoryRefreshMessage();
    void RegisterHandler_ClearNewlyAcquiredFlagMessage();
    void RegisterHandler_SetBackpackSortMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x007321D0
void GUI::GUIInventory::RegisterMessageHandlers()
{
    GUIInventory* self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_PartyBackpackChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_PartyPlotItemsChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_ContainerChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_SelectedGUICharacterChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_SetItemListFilterMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_ForceInventoryRefreshMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_ClearNewlyAcquiredFlagMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_SetBackpackSortMessage();
}
