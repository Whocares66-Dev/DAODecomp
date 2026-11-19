// Candidate for 0x0077D700 SelectHostileUnderCursorMessage::Clone.

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class SelectHostileUnderCursorMessage : public Messages::GameMessage {
public:
    SelectHostileUnderCursorMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0077D700
void * SelectHostileUnderCursorMessage::Clone()
{
    return new SelectHostileUnderCursorMessage(*this);
}
