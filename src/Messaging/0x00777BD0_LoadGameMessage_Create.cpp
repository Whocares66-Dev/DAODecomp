// Candidate for 0x00777BD0 LoadGameMessage::Create.

namespace Messages {
class Message {
public:
    Message();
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
    LoadGameMessage() : Messages::GameMessage() {
        field4 = 0;
        field8 = 0;
    }
    LoadGameMessage(const LoadGameMessage& other) : Messages::GameMessage(other) {
        field4 = other.field4;
        field8 = other.field8;
    }
    static void * Create();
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

// FUNCTION: 0x00777BD0
void * LoadGameMessage::Create()
{
    return new LoadGameMessage();
}
