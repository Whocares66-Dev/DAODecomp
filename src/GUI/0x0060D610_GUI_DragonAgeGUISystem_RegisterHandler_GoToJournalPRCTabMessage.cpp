#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#pragma pointers_to_members(multiple_inheritance)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler;
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* dagInfo, ClassInfo* msgInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

namespace GUI {
class GoToJournalPRCTabMessage {
public:
    static ClassInfo s_classInfo;
};

class GUISystem {
public:
    static ClassInfo s_classInfo;
};
class DragonAgeGUISystem {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1e0];
    bool HandleMessage_GoToJournalPRCTabMessage(void* message);
    void RegisterHandler_GoToJournalPRCTabMessage();
};
}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    int unk4;
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

extern int DAT_00c3340c;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D610
void GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage);
    if ((DAT_00c3340c & 1) == 0) {
        DAT_00c3340c |= 1;
        GUI::GoToJournalPRCTabMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::GoToJournalPRCTabMessage::s_classInfo, h);
}
