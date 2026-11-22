// Keep the registry sender class distinct from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include <GUI/GUIPaperdoll.h>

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
