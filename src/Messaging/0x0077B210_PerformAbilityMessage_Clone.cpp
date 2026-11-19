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

class PerformAbilityMessage : public Messages::GameMessage {
public:
    void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x0077B210
void* PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}
