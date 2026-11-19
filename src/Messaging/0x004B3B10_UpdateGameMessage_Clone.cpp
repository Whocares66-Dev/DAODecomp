// Candidate for 0x004B3B10 UpdateGameMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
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
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x004B3B10
void * UpdateGameMessage::Clone()
{
    return new UpdateGameMessage(*this);
}
