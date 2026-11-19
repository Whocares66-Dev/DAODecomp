// Candidate for 0x00513210 GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage

void* operator_new(unsigned int size);

struct ClassNode {
    int unk0;
    ClassNode* parent;
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};
class GameMessage {
public:
    static ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};
class MessageReceiver {
public:
    static ClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
template<class C, class M, bool (C::*F)(int)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    bool (C::*fn)(int);
};
}

class MessageRegistry {
public:
    void Register(ClassNode* a, ClassNode* b, void* handler);
};
}

class GUICursorRightButtonDownMessage {
public:
    static ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};

namespace GUI {
class ScaleformManager {
public:
    static ClassNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
    bool HandleMessage_GUICursorRightButtonDownMessage(int message);
    void RegisterHandler_GUICursorRightButtonDownMessage();
};
}

// FUNCTION: 0x00512FD0
void GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorRightButtonDownMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage> Handler;
    Handler* h = new Handler();
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0) {
        GUICursorRightButtonDownMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUI::ScaleformManager::GetClassInfo::s_guard & 1) == 0) {
        GUI::ScaleformManager::GetClassInfo::s_guard |= 1;
        GUI::ScaleformManager::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&GUI::ScaleformManager::s_classInfo, &GUICursorRightButtonDownMessage::s_classInfo, h);
}
