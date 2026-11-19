// Candidate for 0x005D4DD0 ResumeGameMessage::Clone.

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

class ResumeGameMessage : public Messages::GameMessage {
public:
    ResumeGameMessage() {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x005D4DD0
void * ResumeGameMessage::Clone()
{
    return new ResumeGameMessage(*this);
}
