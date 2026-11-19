void* operator_new(unsigned int size);

namespace Messages {
class ClassInfo {
public:
    void* unk00;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~Observer();
};

namespace Private {
template<class C>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler();
    virtual void Handle(void* message);
    bool (C::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* registrant, void* classInfo, void* handler);
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class ShowCraftingGUIMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

namespace GUI {
class GUISystem {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public GUISystem, public Messages::Observer {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    void RegisterHandler_ShowCraftingGUIMessage();
    bool HandleMessage_ShowCraftingGUIMessage(void* message);
};
}

// FUNCTION: 0x0060D1E0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCraftingGUIMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem>(
            &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage);
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0) {
        ShowCraftingGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard |= 1;
        if ((GUI::GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUI::GUISystem::GetClassInfo::s_guard |= 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo,
                                       &ShowCraftingGUIMessage::s_classInfo, h);
}
