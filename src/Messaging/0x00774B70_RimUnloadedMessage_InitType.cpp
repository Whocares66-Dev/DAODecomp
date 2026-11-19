// Candidate for 0x00774B70 RimUnloadedMessage::InitType.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class RimUnloadedMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimUnloadedMessage();
    virtual void Read_UInt(void* stream);
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00774B70
void * RimUnloadedMessage::InitType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0) {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}
