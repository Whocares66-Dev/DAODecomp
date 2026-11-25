#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


#include "SmartData/SmartObject.h"
#include "SaveLoadProxy.h"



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
