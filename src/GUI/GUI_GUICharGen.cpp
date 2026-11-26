#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "GUI/GUICharGen.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {

// keeps its own GUIPaperdoll: C2039 'UpdateCharacterPortrait' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void UpdateCharacterPortrait();
};



}

namespace Online {
    void __cdecl UploadCharacterInfo(bool silent);
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectAppearanceAndSoundSetMessage,
    &GUI::GUICharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int* msg);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage;
}

// From src/GUI/0x0073B140_GUI_GUICharGen_RegisterMessageHandlers.cpp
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

// From src/GUI/0x00734390_GUI_GUICharGen_HandleMessage_CharGenUploadInfoMessage.cpp
// FUNCTION: 0x00734390
bool GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage(void* msg)
{
    if (paperdoll110 != 0) {
        paperdoll110->UpdateCharacterPortrait();
        Online::UploadCharacterInfo(false);
        return true;
    }
    return false;
}

// From src/GUI/0x00737D30_GUI_GUICharGen_RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage.cpp
// FUNCTION: 0x00737D30
void GUI::GUICharGen::RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage()
{
    Handler* h = new Handler;
    if ((CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectAppearanceAndSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CharGenSelectAppearanceAndSoundSetMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
