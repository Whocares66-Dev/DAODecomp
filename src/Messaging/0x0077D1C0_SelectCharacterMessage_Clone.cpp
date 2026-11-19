// Candidate for 0x0077D1C0 SelectCharacterMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    int field_4;
};
class GameMessage : public Message {
public:
};
}

class SelectCharacterMessage : public Messages::GameMessage {
public:
    SelectCharacterMessage(const SelectCharacterMessage& other) : Messages::GameMessage(other) {
        field_4 = other.field_4;
    }
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x0077D1C0
void * SelectCharacterMessage::Clone()
{
    return new SelectCharacterMessage(*this);
}
