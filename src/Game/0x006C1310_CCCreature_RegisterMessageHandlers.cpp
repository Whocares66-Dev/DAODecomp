#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


class CCCreature {
public:
    void RegisterHandler_AcquireItemMessage();
    void RegisterHandler_AcquireAllItemsMessage();
    void RegisterHandler_DropItemMessage();
    void RegisterHandler_EquipItemMessage();
    void RegisterHandler_UnequipItemMessage();
    void RegisterHandler_SwitchWeaponSetMessage();
    void RegisterHandler_SwitchWeaponSetNowMessage();
    void RegisterHandler_DisplayFloatyMessage();
    void RegisterHandler_SetQuickslotMessage();
    void RegisterHandler_SetSoundSetMessage();
    void RegisterHandler_PlaySoundSetEntryMessage();
    void RegisterHandler_HideAbilityHeaderMessage();
    void RegisterHandler_ShowAbilityHeaderMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006C1310
void CCCreature::RegisterMessageHandlers()
{
    CCCreature* self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_AcquireItemMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_AcquireAllItemsMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_DropItemMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_EquipItemMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_UnequipItemMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_SwitchWeaponSetMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_SwitchWeaponSetNowMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_DisplayFloatyMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_SetQuickslotMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_SetSoundSetMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_PlaySoundSetEntryMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_HideAbilityHeaderMessage();
    self = (CCCreature*)MessageRegistry::Get();
    self->RegisterHandler_ShowAbilityHeaderMessage();
}
