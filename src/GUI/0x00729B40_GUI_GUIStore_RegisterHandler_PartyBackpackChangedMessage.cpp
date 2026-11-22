// Candidate for 0x00729B40 GUI::GUIStore::RegisterHandler_PartyBackpackChangedMessage.

#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "PartyBackpackChangedMessage.h"
#include "Messages/Private/MessageHandler.h"
#define GUIStore GUIStoreCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIStore

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

// The shared receiver declaration supplies the callback overloads.
class GUIStore : public GUIStoreCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_PartyBackpackChangedMessage(const PartyBackpackChangedMessage&);
    void RegisterHandler_PartyBackpackChangedMessage();
    __forceinline static void GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
    }
};
}

Messages::ClassInfo GUI::GUIStore::s_classInfo;
Messages::ClassInfo PartyBackpackChangedMessage::s_classInfo;
unsigned int PartyBackpackChangedMessage::GetType::s_guard;

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef bool (GUI::GUIStore::*BackpackCallback)(const PartyBackpackChangedMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore,
    PartyBackpackChangedMessage, &GUI::GUIStore::HandleMessage_PartyBackpackChangedMessage> BackpackHandler;

template<> inline BackpackHandler::MemberFunctionMessageHandler()
{
    *reinterpret_cast<BackpackCallback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_PartyBackpackChangedMessage;
}

// FUNCTION: 0x00729B40
void GUI::GUIStore::RegisterHandler_PartyBackpackChangedMessage()
{
    BackpackHandler* h = new BackpackHandler;
    if ((PartyBackpackChangedMessage::GetType::s_guard & 1) == 0) {
        PartyBackpackChangedMessage::GetType::s_guard |= 1;
        PartyBackpackChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&PartyBackpackChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
