#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    int unk0;
    void* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
}

namespace Messages {

}

namespace GUI {
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};

class ShowJournalGUIMessage {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static Messages::ClassInfo* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

class DragonAgeGUISystem : public GUISystem, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x10];
    bool HandleMessage_ShowJournalGUIMessage(void* message);
    void RegisterHandler_ShowJournalGUIMessage();
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(Messages::ClassInfo* dagsInfo, Messages::ClassInfo* showJournalInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

// FUNCTION: 0x0060CFA0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowJournalGUIMessage() {
    ((MessageRegistry*)this)->Register(GetClassInfo(), GUI::ShowJournalGUIMessage::GetType(),
        new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage));
}
