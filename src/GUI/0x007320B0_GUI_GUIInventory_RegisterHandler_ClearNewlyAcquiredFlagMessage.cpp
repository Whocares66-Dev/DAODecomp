// The registry header uses Messages as the name of its sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};
}

// The receiver header declares only the message-handling overloads.
namespace Registration {
class GUIInventory : public GUI::GUIInventory {
public:
    static Messages::ClassInfo s_classInfo;
    static __forceinline void GetClassInfo() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
    }
    bool HandleMessage_ClearNewlyAcquiredFlagMessage(const ClearNewlyAcquiredFlagMessage&);
    void RegisterHandler_ClearNewlyAcquiredFlagMessage();
};
Messages::ClassInfo GUIInventory::s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory,
    ClearNewlyAcquiredFlagMessage, &GUI::GUIInventory::HandleMessage> InventoryHandler;

template<> inline InventoryHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::GUIInventory::*Method)(const ClearNewlyAcquiredFlagMessage&);
    *reinterpret_cast<Method*>(&handlerFn) = &Registration::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage;
}

// FUNCTION: 0x007320B0
void Registration::GUIInventory::RegisterHandler_ClearNewlyAcquiredFlagMessage()
{
    InventoryHandler* h = new InventoryHandler;
    if ((ClearNewlyAcquiredFlagMessage::GetType::s_guard & 1) == 0) {
        ClearNewlyAcquiredFlagMessage::GetType::s_guard |= 1;
        ClearNewlyAcquiredFlagMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ClearNewlyAcquiredFlagMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
