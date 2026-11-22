// The registry's legacy send facade is unrelated to namespace Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Forward-declare the per-type initialization state alongside its class info.
// This header defines the state for CharGenStartMessage but not its base.
#define s_classInfo s_classInfo; struct GetType
#include "CharGenStartMessage.h"
#undef s_classInfo
struct Messages::GameMessage::GetType { static unsigned s_guard; };

// The template header carries callback-only declarations, without the
// registration metadata or the entry point defined in this translation unit.
#define GUILevelUp GUILevelUpCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUILevelUp

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};
class GUICharGenBase : public GUICharGenBaseCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
class GUILevelUp : public GUICharGenBase, public GUILevelUpCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_CharGenStartMessage(const CharGenStartMessage&);
    void RegisterHandler_CharGenStartMessage();
};
Messages::ClassInfo GUICharGenBase::s_classInfo;
unsigned GUICharGenBase::GetClassInfo::s_guard;
Messages::ClassInfo GUILevelUp::s_classInfo;
unsigned GUILevelUp::GetClassInfo::s_guard;
}
unsigned Messages::GameMessage::GetType::s_guard;
unsigned CharGenStartMessage::GetType::s_guard;
void* __cdecl operator_new(unsigned int size);

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef bool (GUI::GUILevelUp::*LevelUpCallback)(const CharGenStartMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenStartMessage, &GUI::GUILevelUp::HandleMessage_CharGenStartMessage> StartHandler;
template<> inline StartHandler::MemberFunctionMessageHandler() {
    *reinterpret_cast<LevelUpCallback*>(&handlerFn) = &GUI::GUILevelUp::HandleMessage_CharGenStartMessage;
}

// FUNCTION: 0x00733E90
void GUI::GUILevelUp::RegisterHandler_CharGenStartMessage()
{
    StartHandler* h;
    void* mem = operator_new(sizeof(StartHandler));
    if (mem != 0) {
        h = static_cast<StartHandler*>(mem);
        h->StartHandler::MemberFunctionMessageHandler();
        h = static_cast<StartHandler*>(mem);
    } else {
        h = 0;
    }
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0) {
        CharGenStartMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = GUIScene::GetClassInfo();
        }
        s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned*>(&s_classInfo), reinterpret_cast<unsigned*>(&CharGenStartMessage::s_classInfo), reinterpret_cast<unsigned>(h));
}
