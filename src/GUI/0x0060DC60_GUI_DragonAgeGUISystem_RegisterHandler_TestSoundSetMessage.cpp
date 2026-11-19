namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
}

namespace Messages {
class ClassInfo {
public:
    int id;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* message, void* handler);
};
}

namespace GUI {
class TestSoundSetMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};

class DragonAgeGUISystem : public StubBaseA, public StubBaseB {
public:
    bool HandleMessage_TestSoundSetMessage(void* message);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    void RegisterHandler_TestSoundSetMessage();
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : handler(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::DragonAgeGUISystem::*handler)(void*);
};
}
}

// FUNCTION: 0x0060DC60
void GUI::DragonAgeGUISystem::RegisterHandler_TestSoundSetMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_TestSoundSetMessage);
    unsigned int bit = 1;
    if ((TestSoundSetMessage::GetType::s_guard & bit) == 0) {
        TestSoundSetMessage::GetType::s_guard = TestSoundSetMessage::GetType::s_guard | bit;
        TestSoundSetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DragonAgeGUISystem::GetClassInfo::s_guard & bit) == 0) {
        DragonAgeGUISystem::GetClassInfo::s_guard = DragonAgeGUISystem::GetClassInfo::s_guard | bit;
        if ((GUISystem::GetClassInfo::s_guard & bit) == 0) {
            GUISystem::GetClassInfo::s_guard = GUISystem::GetClassInfo::s_guard | bit;
            GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&DragonAgeGUISystem::s_classInfo, &TestSoundSetMessage::s_classInfo, h);
}
