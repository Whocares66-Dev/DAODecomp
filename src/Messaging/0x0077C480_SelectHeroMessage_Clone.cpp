namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    virtual ~Message();
    virtual void Read_Int(void* stream);
};
class GameMessage : public Message {
public:
};
}

class SelectHeroMessage : public Messages::GameMessage {
public:
    SelectHeroMessage(const SelectHeroMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x0077C480
void * SelectHeroMessage::Clone()
{
    return new SelectHeroMessage(*this);
}
