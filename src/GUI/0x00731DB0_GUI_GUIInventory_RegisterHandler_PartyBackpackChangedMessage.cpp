#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "PartyBackpackChangedMessage.h"

// The registry declares its own vector model and legacy Messages facade.
#define vector RegistryVector
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#undef vector

namespace SmartData {
class StubAttr {
public:
    int unk0;
};
class SmartObject : public Messages::Observer, public StubAttr {};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static Messages::ClassInfo* GetClassInfo();
};
}

// Extend the receiver declaration with the registration members used in this unit.
#define GUIInventory GUIInventory : public GUIScene
#define HandleMessage(argument) HandleMessage(argument); __if_exists(OnNotifierDestroyed) { \
    __if_not_exists(RegisterHandler_PartyBackpackChangedMessage) { \
        static Messages::ClassInfo s_classInfo; \
        static void GetClassInfo(); \
        void RegisterHandler_PartyBackpackChangedMessage(); \
        bool HandleMessage_ForceInventoryRefreshMessage(void* message); \
    } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef GUIInventory

__forceinline void GUI::GUIInventory::GetClassInfo() {
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
}

Messages::ClassInfo GUI::GUIInventory::s_classInfo;
Messages::ClassInfo PartyBackpackChangedMessage::s_classInfo;
unsigned int PartyBackpackChangedMessage::GetType::s_guard;

namespace Messages {
namespace Private {
inline MessageHandler::MessageHandler() {}
typedef MemberFunctionMessageHandler<GUI::GUIInventory, PartyBackpackChangedMessage,
    &GUI::GUIInventory::HandleMessage> BackpackHandler;

template<> inline BackpackHandler::MemberFunctionMessageHandler()
{
    // The executable folds the backpack callback into the inventory refresh handler.
    typedef bool (GUI::GUIInventory::*Callback)(void*);
    Callback callback = &GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
    *reinterpret_cast<Callback*>(&handlerFn) = callback;
}
}
}

// FUNCTION: 0x00731DB0
void GUI::GUIInventory::RegisterHandler_PartyBackpackChangedMessage()
{
    Messages::Private::BackpackHandler* h = new Messages::Private::BackpackHandler;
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
