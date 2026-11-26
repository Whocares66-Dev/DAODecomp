#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#include "CharGenResetCreatureMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared receiver declarations contain only callback overloads.
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"

#include "GUI/GUIScene.h"
namespace GUI {

class GUICharGenBase : public GUIScene {
public:
    static Messages::ClassInfo s_classInfo;
    struct StaticClassInfo { static unsigned s_guard; };
};
class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static Messages::ClassInfo s_classInfo;
    struct StaticClassInfo { static unsigned s_guard; };
    void RegisterHandler_CharGenResetCreatureMessage();
    bool HandleMessage_CharGenResetCreatureMessage(const CharGenResetCreatureMessage& msg);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

template<class H, class C, class M>
__forceinline H* ConstructHandler(void* mem, bool (C::*callback)(const M&))
{
    H* h = new (mem) H;
    reinterpret_cast<bool (C::*&)(const M&)>(h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x007388C0
void GUI::GUICharGen::RegisterHandler_CharGenResetCreatureMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen,
        CharGenResetCreatureMessage, &GUICharGen::HandleMessage_CharGenResetCreatureMessage> Handler;
    Handler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = ConstructHandler<Handler, GUICharGen, CharGenResetCreatureMessage>(mem, &GUICharGen::HandleMessage_CharGenResetCreatureMessage);
    } else {
        h = 0;
    }
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0) {
        CharGenResetCreatureMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenResetCreatureMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::StaticClassInfo::s_guard & 1) == 0) {
        GUICharGen::StaticClassInfo::s_guard |= 1;
        if ((GUICharGenBase::StaticClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::StaticClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)static_cast<Messages::ClassInfo* (*)(...)>(&GUI::GUIScene::GetClassInfo)();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUICharGen::s_classInfo), reinterpret_cast<unsigned int*>(&CharGenResetCreatureMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}






