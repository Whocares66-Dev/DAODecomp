// Candidate for 0x00779330 RestoreDefaultsMessage::Create.

void* operator_new(unsigned int size);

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

class RestoreDefaultsMessage : public Messages::GameMessage {
public:
    RestoreDefaultsMessage() {
        unk4 = 0;
    }
    RestoreDefaultsMessage(const RestoreDefaultsMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x00779330
void* RestoreDefaultsMessage::Create()
{
    return new RestoreDefaultsMessage();
}
