struct ClassInfo {
    int id;
    void* parent;
};

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int pad4;
};
template<class T, class M, bool (T::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (T::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler();
    bool (T::*fn)(void*);
};
}
}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class MessageRegistry {
public:
    void Register(ClassInfo* receiver, ClassInfo* type, void* handler);
};

namespace GUI {
class GoToLevelUpMessage : public Messages::Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class GUISystem : public IGUISystem {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class StubObserver {
public:
    virtual void OnNotify(void* message);
    int unkObs;
};

class DragonAgeGUISystem : public GUI::GUISystem, public StubObserver {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
    bool HandleMessage_GoToLevelUpMessage(void* message);
    void RegisterHandler_GoToLevelUpMessage();
};
}

namespace GUI {
    unsigned int GoToLevelUpMessage::GetType::s_guard;
    unsigned int GUISystem::GetClassInfo::s_guard;
    unsigned int DragonAgeGUISystem::GetClassInfo::s_guard;
    ClassInfo GoToLevelUpMessage::s_classInfo;
    ClassInfo GUISystem::s_classInfo;
    ClassInfo DragonAgeGUISystem::s_classInfo;
}

// FUNCTION: 0x0060D730
void GUI::DragonAgeGUISystem::RegisterHandler_GoToLevelUpMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToLevelUpMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage> Handler;
    Handler* h = new Handler(&GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage);
    if ((GUI::GoToLevelUpMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToLevelUpMessage::GetType::s_guard = GUI::GoToLevelUpMessage::GetType::s_guard | 1;
        GUI::GoToLevelUpMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard = GUI::DragonAgeGUISystem::GetClassInfo::s_guard | 1;
        if ((GUI::GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUI::GUISystem::GetClassInfo::s_guard = GUI::GUISystem::GetClassInfo::s_guard | 1;
            GUI::GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::GoToLevelUpMessage::s_classInfo, h);
}
