#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {

class GUICharGenBase {
public:
    void RegisterMessageHandlers();
};

class GUICharGen : public GUICharGenBase {
public:
    void RegisterHandler_CharGenResetCreatureMessage();
    void RegisterHandler_CharGenStartMessage();
    void RegisterHandler_CharGenSelectGenderMessage();
    void RegisterHandler_CharGenSelectRaceMessage();
    void RegisterHandler_CharGenSelectClassMessage();
    void RegisterHandler_CharGenSelectSpecializationMessage();
    void RegisterHandler_CharGenSelectBackgroundMessage();
    void RegisterHandler_CharGenStartAppearanceSceneMessage();
    void RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();
    void RegisterHandler_CharGenSelectNameMessage();
    void RegisterHandler_UpdateHeroAppearanceMessage();
    void RegisterHandler_ImportHeroMessage();
    void RegisterHandler_CharGenUpdateBeardMessage();
    void RegisterHandler_CharGenUploadInfoMessage();
    void RegisterHandler_CharGenSaveInfoMessage();
    void RegisterMessageHandlers();
};

}

// FUNCTION: 0x0073B140
void GUI::GUICharGen::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUICharGen* self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenResetCreatureMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectGenderMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectRaceMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectClassMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectSpecializationMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectBackgroundMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartAppearanceSceneMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectNameMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_UpdateHeroAppearanceMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_ImportHeroMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenUpdateBeardMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenUploadInfoMessage();
    self = (GUICharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSaveInfoMessage();
}
