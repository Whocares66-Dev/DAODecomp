void* __cdecl operator_new(unsigned int size);

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class DeleteHeroMessage;
class SaveLoadProxy;

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* info, ClassInfo* classInfo, void* handler);
};

namespace Private {
template <class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*fn)(const M&);
    MemberFunctionMessageHandler() : fn(F) {}
};
}
}

class DeleteHeroMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Messages {
class Observer {
public:
    virtual ~Observer() {}
    int unk4;
};
}
class SaveLoadProxyBase {
public:
    virtual ~SaveLoadProxyBase() {}
    int unk4;
};

class SaveLoadProxy : public SaveLoadProxyBase, public Messages::Observer {
public:
    bool HandleMessage_DeleteHeroMessage(const DeleteHeroMessage& message);
    static void* StaticClassInfo();
    void RegisterHandler_DeleteHeroMessage();
};

// FUNCTION: 0x006D1530
void SaveLoadProxy::RegisterHandler_DeleteHeroMessage()
{
    Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage, &SaveLoadProxy::HandleMessage_DeleteHeroMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage, &SaveLoadProxy::HandleMessage_DeleteHeroMessage>();
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0) {
        DeleteHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteHeroMessage::s_classInfo, h);
}
