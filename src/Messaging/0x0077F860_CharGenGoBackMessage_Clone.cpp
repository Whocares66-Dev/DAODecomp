namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
class GameMessage : public Message {
public:
};
}

class CharGenGoBackMessage : public Messages::GameMessage {
public:
    CharGenGoBackMessage() : Messages::GameMessage() {}
    CharGenGoBackMessage(const CharGenGoBackMessage& other) : Messages::GameMessage(other) {}
    virtual void vf18();
    virtual void GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0077F860
void * CharGenGoBackMessage::Clone()
{
    return new CharGenGoBackMessage(*this);
}
