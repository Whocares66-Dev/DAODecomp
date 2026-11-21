#include <new>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "PartyPlotItemsChangedMessage.h"  // verified class header (tools/adopt.py)
#pragma pointers_to_members(full_generality, multiple_inheritance)
void* __cdecl operator_new(unsigned int size);

namespace Messages {




namespace Private {
class MemberFunctionMessageHandler;
}
}

class MessageRegistry {
public:
    void Register(void* ownerClass, void* msgClass, void* handler);
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIInventory : public GUIScene, public Messages::Observer {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_PartyPlotItemsChangedMessage(void* msg);
    void RegisterHandler_PartyPlotItemsChangedMessage();
};
}



namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIInventory::*f)(void*)) { fn = f; }
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::GUIInventory::*fn)(void*);
};
}
}


GUI::GUIInventory::ClassNode GUI::GUIInventory::s_classInfo;
unsigned PartyPlotItemsChangedMessage::GetType::s_guard;
unsigned GUI::GUIInventory::GetClassInfo::s_guard;

// FUNCTION: 0x00731E30
void GUI::GUIInventory::RegisterHandler_PartyPlotItemsChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUIInventory::HandleMessage_PartyPlotItemsChangedMessage);
    if ((PartyPlotItemsChangedMessage::GetType::s_guard & 1) == 0) {
        PartyPlotItemsChangedMessage::GetType::s_guard = PartyPlotItemsChangedMessage::GetType::s_guard | 1;
        PartyPlotItemsChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard = GUIInventory::GetClassInfo::s_guard | 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUIInventory::s_classInfo, &PartyPlotItemsChangedMessage::s_classInfo, h);
}
