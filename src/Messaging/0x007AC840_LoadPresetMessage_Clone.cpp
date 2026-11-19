namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf20();
    virtual ~Message();
    virtual void vf28();
};
class GameMessage : public Message {
public:
};
}

class LoadPresetMessage : public Messages::GameMessage {
public:
    LoadPresetMessage(const LoadPresetMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);

    int unk4;
    int unk8;
};

// FUNCTION: 0x007AC840
void* LoadPresetMessage::Clone()
{
    return new LoadPresetMessage(*this);
}
