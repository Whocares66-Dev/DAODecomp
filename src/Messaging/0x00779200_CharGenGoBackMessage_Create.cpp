// Candidate for 0x00779200 CharGenGoBackMessage::Create.

namespace Messages {
class Message {
public:
    Message();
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

// FUNCTION: 0x00779200
void * CharGenGoBackMessage::Create()
{
    return new CharGenGoBackMessage();
}
