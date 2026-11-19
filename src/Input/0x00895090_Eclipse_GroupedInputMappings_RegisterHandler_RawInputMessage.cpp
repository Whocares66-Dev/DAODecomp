struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* __cdecl operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
}

class RawInputMessage : public Messages::GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class OtherBase {
public:
    virtual void Dummy();
};

namespace SmartData {
class SmartObject : public Messages::Message, public OtherBase {
public:
    virtual ~SmartObject();
};
}

namespace Eclipse {
class GroupedInputMappings : public SmartData::SmartObject {
public:
    static void* StaticClassInfo();
    bool HandleRawInput(const RawInputMessage& msg);
    void RegisterHandler_RawInputMessage();
    static ClassInfo s_classInfo;
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

namespace Messages {
namespace Private {
template <class C, class M, bool (C::*F)(const M&)> struct MemberFunctionMessageHandler {
    MemberFunctionMessageHandler() : fn(F) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (Eclipse::GroupedInputMappings::*fn)(const RawInputMessage&);
};
}
}

// FUNCTION: 0x00895090
void Eclipse::GroupedInputMappings::RegisterHandler_RawInputMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GroupedInputMappings, RawInputMessage, &GroupedInputMappings::HandleRawInput> Handler;
    Handler* h = new Handler();
    if (!(RawInputMessage::GetType::s_guard & 1)) {
        RawInputMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &RawInputMessage::s_classInfo, h);
}
