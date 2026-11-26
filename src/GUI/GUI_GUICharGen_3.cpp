#include "GUI/GUICharGen.h"
#include "UpdateHeroAppearanceMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {

// keeps its own GUIPaperdoll: C2039 'Update' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void Update(float dt);
};



}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, UpdateHeroAppearanceMessage,
    &GUI::GUICharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int* msg);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage;
}

// From src/GUI/0x007343C0_GUI_GUICharGen_UpdatePaperdoll.cpp
// FUNCTION: 0x007343C0
void GUI::GUICharGen::UpdatePaperdoll(float dt)
{
    if (paperdoll110 != 0) {
        paperdoll110->Update(dt);
    }
}

// From src/GUI/0x00738970_GUI_GUICharGen_RegisterHandler_UpdateHeroAppearanceMessage.cpp
// FUNCTION: 0x00738970
void GUI::GUICharGen::RegisterHandler_UpdateHeroAppearanceMessage()
{
    Handler* h = new Handler;
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0) {
        UpdateHeroAppearanceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UpdateHeroAppearanceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdateHeroAppearanceMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
