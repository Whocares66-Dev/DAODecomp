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

class CenterOnObjectUnderCursorMessage : public Messages::GameMessage {
public:
    CenterOnObjectUnderCursorMessage() {}
    static Messages::Message* Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077D7E0
void * CenterOnObjectUnderCursorMessage::Clone()
{
    return new CenterOnObjectUnderCursorMessage(*this);
}
