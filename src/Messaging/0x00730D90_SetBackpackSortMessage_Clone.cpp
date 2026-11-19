// Candidate for 0x00730D90 SetBackpackSortMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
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

class SetBackpackSortMessage : public Messages::Message {
public:
    SetBackpackSortMessage(const SetBackpackSortMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    void* Clone_();
    unsigned int unk4;
};

// FUNCTION: 0x00730D90
void* SetBackpackSortMessage::Clone()
{
    return new SetBackpackSortMessage(*this);
}
