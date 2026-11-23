#include <new>
#include "Messages/Observer.h"
#include "PartyPlotItemsChangedMessage.h"
#include "Messages/Private/MessageHandler.h"

// The registry and observer headers model different parts of the VC8 vector.
#define vector RegistryVector
#define Messages RegistryMessageSender
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef Messages
#undef vector

#define GUIInventory GUIInventoryCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIInventory

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIInventory : public GUIScene, public Messages::Observer, public GUIInventoryCallbacks {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_PartyPlotItemsChangedMessage(const PartyPlotItemsChangedMessage& message);
    void RegisterHandler_PartyPlotItemsChangedMessage();
};
}

GUI::GUIInventory::ClassNode GUI::GUIInventory::s_classInfo;
unsigned PartyPlotItemsChangedMessage::GetType::s_guard;
unsigned GUI::GUIInventory::GetClassInfo::s_guard;

namespace Messages {
namespace Private {
template<>
inline MemberFunctionMessageHandler<GUI::GUIInventory, PartyPlotItemsChangedMessage,
    &GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage>::MemberFunctionMessageHandler()
{
    bool (GUI::GUIInventory::*callback)(const PartyPlotItemsChangedMessage&) = &GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage;
    typedef bool (GUI::GUIInventory::*Callback)(const PartyPlotItemsChangedMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = callback;
}
}
}

// FUNCTION: 0x00731E30
void GUI::GUIInventory::RegisterHandler_PartyPlotItemsChangedMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIInventory,
        PartyPlotItemsChangedMessage, &GUIInventory::HandleMessage_PartyPlotItemsChangedMessage> Handler;
    Handler* h = new Handler;
    if ((PartyPlotItemsChangedMessage::GetType::s_guard & 1) == 0) {
        PartyPlotItemsChangedMessage::GetType::s_guard = PartyPlotItemsChangedMessage::GetType::s_guard | 1;
        PartyPlotItemsChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard = GUIInventory::GetClassInfo::s_guard | 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned*>(&GUIInventory::s_classInfo), reinterpret_cast<unsigned*>(&PartyPlotItemsChangedMessage::s_classInfo), reinterpret_cast<unsigned>(h));
}
