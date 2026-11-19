void* operator new(unsigned int size);

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    Message(const Message& other);
    int unk4;
};
class GameMessage : public Message {
public:
};
}

class RawInputMessage : public Messages::GameMessage {
public:
    RawInputMessage(const RawInputMessage& other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
    }
    virtual void* GetType();
    virtual void* Clone();
};

// FUNCTION: 0x0077FBE0
void* RawInputMessage::Clone()
{
    return new RawInputMessage(*this);
}
