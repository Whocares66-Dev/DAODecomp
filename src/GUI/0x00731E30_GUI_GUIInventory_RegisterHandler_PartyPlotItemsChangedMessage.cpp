#include <new>
#include "Messages/Observer.h"
#include "PartyPlotItemsChangedMessage.h"
#include "Messages/Private/MessageHandler.h"

#include "MessageRegistry.h"

#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

#include "GUI/GUIScene.h"
namespace GUI {


class GUIInventory : public GUIScene, public Messages::Observer {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct StaticClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_PartyPlotItemsChangedMessage(const PartyPlotItemsChangedMessage& message);
    void RegisterHandler_PartyPlotItemsChangedMessage();
};
}

unsigned PartyPlotItemsChangedMessage::GetType::s_guard;
unsigned GUI::GUIInventory::StaticClassInfo::s_guard;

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
    if ((GUIInventory::StaticClassInfo::s_guard & 1) == 0) {
        GUIInventory::StaticClassInfo::s_guard = GUIInventory::StaticClassInfo::s_guard | 1;
        GUIInventory::s_classInfo.parent = static_cast<Messages::ClassInfo* (*)(...)>(&GUI::GUIScene::GetClassInfo)();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned*>(&GUIInventory::s_classInfo), reinterpret_cast<unsigned*>(&PartyPlotItemsChangedMessage::s_classInfo), reinterpret_cast<unsigned>(h));
}
