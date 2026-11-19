// Candidate for 0x00692720 GameModeCutscene::RegisterHandler_SkipCutsceneMessage.

#pragma pointers_to_members(full_generality, multiple_inheritance)

namespace Messages {
struct ClassInfo {
    int unk0;
    void* parent;
};

class Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class GameMessage : public Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* type, void* handler);
};

namespace Private {
template <class C, class M, class F>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    void (C::*fn)(M*);
    MemberFunctionMessageHandler(void (C::*f)(M*)) : fn(f) {}
};
}
}

class SkipCutsceneMessage : public Messages::GameMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeCutscene : public GameMode {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    void HandleMessage_SkipCutsceneMessage(SkipCutsceneMessage* m);
    void RegisterHandler_SkipCutsceneMessage();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00692720
void GameModeCutscene::RegisterHandler_SkipCutsceneMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage, void> Handler;
    Handler* h = new Handler(&GameModeCutscene::HandleMessage_SkipCutsceneMessage);
    if (!(SkipCutsceneMessage::GetType::s_guard & 1)) {
        SkipCutsceneMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipCutsceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeCutscene::GetClassInfo::s_guard & 1)) {
        GameModeCutscene::GetClassInfo::s_guard |= 1;
        GameModeCutscene::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(&GameModeCutscene::s_classInfo, &SkipCutsceneMessage::s_classInfo, h);
}
