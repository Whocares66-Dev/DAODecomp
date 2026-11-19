namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
};
class GameMessage : public Message {
public:
};
}

class ValidateActionMessage : public Messages::GameMessage {
public:
    ValidateActionMessage(const ValidateActionMessage& other) : Messages::GameMessage(other) {
        data4 = other.data4;
    }
    virtual void* GetType();
    virtual void* Clone();
    int data4;
};

// FUNCTION: 0x007ACBC0
void* ValidateActionMessage::Clone()
{
    return new ValidateActionMessage(*this);
}
