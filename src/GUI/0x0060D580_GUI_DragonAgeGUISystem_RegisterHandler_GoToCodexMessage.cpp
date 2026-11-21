#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    int id;
    void* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};




}

namespace GUI {
class GoToCodexMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

class GUISystem {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_GoToCodexMessage(void* message);
    void RegisterHandler_GoToCodexMessage();
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(void*);
    MemberFunctionMessageHandler(HandlerFn f) : fn(f) {}
    virtual void Handle(void* message);
    HandlerFn fn;
};
}
}

class MessageRegistry {
public:
    void Register(Messages::ClassInfo* owner, Messages::ClassInfo* type, void* handler);
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

unsigned int GUI::GoToCodexMessage::GetType::s_guard;
unsigned int GUI::DragonAgeGUISystem::GetClassInfo::s_guard;
unsigned int GUI::GUISystem::GetClassInfo::s_guard;
Messages::ClassInfo GUI::DragonAgeGUISystem::s_classInfo;
Messages::ClassInfo GUI::GoToCodexMessage::s_classInfo;
Messages::ClassInfo GUI::GUISystem::s_classInfo;

// FUNCTION: 0x0060D580
void GUI::DragonAgeGUISystem::RegisterHandler_GoToCodexMessage()
{
    void* p = operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (p != 0) {
        ((Messages::Private::MemberFunctionMessageHandler*)p)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage);
        h = (Messages::Private::MemberFunctionMessageHandler*)p;
    } else {
        h = 0;
    }
    if ((GoToCodexMessage::GetType::s_guard & 1) == 0) {
        GoToCodexMessage::GetType::s_guard = GoToCodexMessage::GetType::s_guard | 1;
        GoToCodexMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        DragonAgeGUISystem::GetClassInfo::s_guard = DragonAgeGUISystem::GetClassInfo::s_guard | 1;
        if ((GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUISystem::GetClassInfo::s_guard = GUISystem::GetClassInfo::s_guard | 1;
            GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&DragonAgeGUISystem::s_classInfo, &GoToCodexMessage::s_classInfo, h);
}
