// Candidate for 0x00776910 WorldMapClosedMessage::Create.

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
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class WorldMapClosedMessage : public Messages::GameMessage {
public:
    WorldMapClosedMessage() : value(0) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    int value;
};

// FUNCTION: 0x00776910
void * WorldMapClosedMessage::Create()
{
    return new WorldMapClosedMessage();
}
