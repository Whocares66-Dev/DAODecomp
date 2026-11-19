// Candidate for 0x0077D620 SelectPartyMemberUnderCursorMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class SelectPartyMemberUnderCursorMessage : public Messages::GameMessage {
public:
    void* GetType();
    void* Clone();
    void* InitType();
    void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    unsigned char flag4;
};

// FUNCTION: 0x0077D620
void* SelectPartyMemberUnderCursorMessage::Clone()
{
    return new SelectPartyMemberUnderCursorMessage(*this);
}
