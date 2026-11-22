#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
namespace GUI {
class GUIContentManager {
public:
    void RegisterHandler_AddInDetailsMessage();
    void RegisterHandler_AddInEnableMessage();
    void RegisterHandler_AddInDisableMessage();
    void RegisterHandler_AddInStatusMessage();
    void RegisterHandler_GoToRedeemCodeMessage();
    void RegisterHandler_GUIPRCDialogResultMessage();
    void RegisterMessageHandlers();
};
}


// FUNCTION: 0x00723EA0
void GUI::GUIContentManager::RegisterMessageHandlers()
{
    GUI::GUIContentManager* self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInDetailsMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInEnableMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInDisableMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_AddInStatusMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_GoToRedeemCodeMessage();
    self = reinterpret_cast<GUI::GUIContentManager*>(MessageRegistry::Get());
    self->RegisterHandler_GUIPRCDialogResultMessage();
}
