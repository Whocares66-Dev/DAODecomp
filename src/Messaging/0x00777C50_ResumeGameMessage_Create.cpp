// Candidate for 0x00777C50 ResumeGameMessage::Create.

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

// FUNCTION: 0x00777C50
void * ResumeGameMessage::Create()
{
    return new ResumeGameMessage();
}
