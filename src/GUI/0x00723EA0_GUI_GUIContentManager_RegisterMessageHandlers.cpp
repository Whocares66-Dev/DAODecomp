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

class MessageRegistry {
public:
    static GUI::GUIContentManager* Get();
};

// FUNCTION: 0x00723EA0
void GUI::GUIContentManager::RegisterMessageHandlers()
{
    GUI::GUIContentManager* self = MessageRegistry::Get();
    self->RegisterHandler_AddInDetailsMessage();
    self = MessageRegistry::Get();
    self->RegisterHandler_AddInEnableMessage();
    self = MessageRegistry::Get();
    self->RegisterHandler_AddInDisableMessage();
    self = MessageRegistry::Get();
    self->RegisterHandler_AddInStatusMessage();
    self = MessageRegistry::Get();
    self->RegisterHandler_GoToRedeemCodeMessage();
    self = MessageRegistry::Get();
    self->RegisterHandler_GUIPRCDialogResultMessage();
}
