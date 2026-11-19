// Candidate for 0x007B79D0 GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage.

struct ClassNode {
    int unk0;
    ClassNode* parent;
};

namespace GUI {
class GUIPaperdoll;
}

class CharGenAssignAttributeMessage;

namespace Messages {
class MessageReceiver {
public:
    static ClassNode s_classInfo;
};

class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    static ClassNode s_classInfo;
    struct GetType { static unsigned s_guard; };
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
template<class T, class M, bool (T::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual void Handle(void* msg);
    bool (T::*fn_)(void*);
    MemberFunctionMessageHandler() : fn_(F) {}
};
}
}

class CharGenAssignAttributeMessage : public Messages::GameMessage {
public:
    static ClassNode s_classInfo;
    struct GetType { static unsigned s_guard; };
};

class MessageRegistry {
public:
    void Register(ClassNode* owner, ClassNode* msgType, void* handler);
};

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Message {
public:
};
}

namespace GUI {
// keeps its own GUIPaperdoll: DIFFERS 0x007b79d0 GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage  (131 bytes, original 137)
class GUIPaperdoll : public SmartData::SmartObject {
public:
    void RegisterHandler_CharGenAssignAttributeMessage();
    bool HandleMessage_CharGenAssignAttributeMessage(void* msg);
    static ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
}

void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x007B79D0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, CharGenAssignAttributeMessage, &GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, CharGenAssignAttributeMessage, &GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage>();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0) {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUIPaperdoll::GetClassInfo::s_guard = GUIPaperdoll::GetClassInfo::s_guard | 1;
        GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&GUIPaperdoll::s_classInfo, &CharGenAssignAttributeMessage::s_classInfo, h);
}
