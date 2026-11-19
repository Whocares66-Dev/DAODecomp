// Candidate for 0x00616B10 LoadGameMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class LoadGameMessage : public Messages::GameMessage {
public:
    LoadGameMessage(const LoadGameMessage& other) : Messages::GameMessage(other) {
        field4 = other.field4;
        field8 = other.field8;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    int field8;
};

// FUNCTION: 0x00616B10
void * LoadGameMessage::Clone()
{
    return new LoadGameMessage(*this);
}
