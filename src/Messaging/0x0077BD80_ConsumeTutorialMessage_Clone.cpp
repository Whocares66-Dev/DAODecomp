// Candidate for 0x0077BD80 ConsumeTutorialMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class ConsumeTutorialMessage : public Messages::GameMessage {
public:
    ConsumeTutorialMessage(const ConsumeTutorialMessage& other) : Messages::GameMessage(other) {
        flag4 = other.flag4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned char flag4;
};

// FUNCTION: 0x0077BD80
void* ConsumeTutorialMessage::Clone()
{
    return new ConsumeTutorialMessage(*this);
}

