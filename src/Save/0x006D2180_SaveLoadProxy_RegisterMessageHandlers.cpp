#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace SmartData {
class SmartObject {
public:
};
}

class SaveLoadProxy : public SmartData::SmartObject {
public:
    void RegisterHandler_SetSaveLoadModeMessage();
    void RegisterHandler_SaveGameMessage();
    void RegisterHandler_LoadGameMessage();
    void RegisterHandler_ResumeGameMessage();
    void RegisterHandler_LoadExternalSaveMessage();
    void RegisterHandler_DeleteSaveGameMessage();
    void RegisterHandler_SaveKeyFrameMessage();
    void RegisterHandler_RefreshHeroesMessage();
    void RegisterHandler_RefreshHeroesForImportMessage();
    void RegisterHandler_SelectHeroMessage();
    void RegisterHandler_DeleteHeroMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006D2180
void SaveLoadProxy::RegisterMessageHandlers()
{
    SaveLoadProxy* self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SetSaveLoadModeMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_ResumeGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_LoadExternalSaveMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_DeleteSaveGameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SaveKeyFrameMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesForImportMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_SelectHeroMessage();
    self = (SaveLoadProxy*)MessageRegistry::Get();
    self->RegisterHandler_DeleteHeroMessage();
}
