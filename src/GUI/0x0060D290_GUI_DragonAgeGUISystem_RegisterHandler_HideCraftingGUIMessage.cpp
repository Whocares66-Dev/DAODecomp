struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

extern int DAT_00c331e0;
extern int DAT_00c1d264;
extern int DAT_00c335e0;
extern int DAT_00c31624;

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUISystem : public StubBaseA, public StubBaseB {
public:
    static ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public GUISystem {
public:
    static ClassInfo s_classInfo;
    bool HandleMessage_HideCraftingGUIMessage(void* message);
    void RegisterHandler_HideCraftingGUIMessage();
};
}

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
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
    void Register(ClassInfo* guiClass, ClassInfo* msgClass, Messages::Private::MemberFunctionMessageHandler* handler);
};

class HideCraftingGUIMessage {
public:
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x0060D290
void GUI::DragonAgeGUISystem::RegisterHandler_HideCraftingGUIMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage);
    if ((DAT_00c331e0 & 1) == 0) {
        DAT_00c331e0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUI::GUISystem::s_classInfo.parent = (ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &HideCraftingGUIMessage::s_classInfo, h);
}
