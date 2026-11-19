namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class AddInDisableMessage : public Messages::Message {
public:
    AddInDisableMessage(const AddInDisableMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x00723090
void* AddInDisableMessage::Clone()
{
    return new AddInDisableMessage(*this);
}
