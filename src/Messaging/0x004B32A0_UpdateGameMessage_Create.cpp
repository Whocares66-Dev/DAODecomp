// Candidate for 0x004B32A0 UpdateGameMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
    // sizeof = 0x4
};
}

class UpdateGameMessage : public Messages::Message {
public:
    UpdateGameMessage() {}
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x004B32A0
void * UpdateGameMessage::Create()
{
    return new UpdateGameMessage;
}
