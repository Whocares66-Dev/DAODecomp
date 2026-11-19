class MessageRegistry {
public:
    static void* Get();
};

namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    void RegisterHandler_EquipmentChangedMessage();
    void RegisterHandler_RotatePaperdollLeftMessage();
    void RegisterHandler_RotatePaperdollRightMessage();
    void RegisterHandler_RotatePaperdollCameraMessage();
    void RegisterHandler_SetCameraPresetMessage();
    void RegisterHandler_UpdatePortraitMessage();
    void RegisterHandler_CharGenAssignAttributeMessage();
    void RegisterHandler_CharGenAssignAbilityMessage();
    void RegisterHandler_LoadSeededCharactersMessage();
    void RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x007BD640
void GUI::GUIPaperdoll::RegisterMessageHandlers()
{
    GUIPaperdoll* self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_EquipmentChangedMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollLeftMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollRightMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollCameraMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_SetCameraPresetMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_UpdatePortraitMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_LoadSeededCharactersMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();
}
