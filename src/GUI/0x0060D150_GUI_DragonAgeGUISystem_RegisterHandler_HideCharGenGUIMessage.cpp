// Candidate for 0x0060D150 GUI::DragonAgeGUISystem::RegisterHandler_HideCharGenGUIMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace GUI {
class HideCharGenGUIMessage {
public:
    static ClassInfo s_classInfo;
};

class GUISystem {
public:
    static ClassInfo s_classInfo;
};

#pragma pointers_to_members(full_generality, multiple_inheritance)
class DragonAgeGUISystem {
public:
    static ClassInfo s_classInfo;
    char pad0[0x1e0];
    void RegisterHandler_HideCharGenGUIMessage();
    bool HandleMessage_HideCharGenGUIMessage(void* message);
};
}

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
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
    void Register(ClassInfo* dagsInfo, ClassInfo* hideInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

extern int DAT_00c33334;
extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D150
void GUI::DragonAgeGUISystem::RegisterHandler_HideCharGenGUIMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage);
    if ((DAT_00c33334 & 1) == 0) {
        DAT_00c33334 |= 1;
        GUI::HideCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::HideCharGenGUIMessage::s_classInfo, h);
}
