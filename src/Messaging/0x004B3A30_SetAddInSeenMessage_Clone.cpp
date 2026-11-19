// Candidate for 0x004B3A30 SetAddInSeenMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetAddInSeenMessage : public Messages::Message {
public:
    SetAddInSeenMessage(const SetAddInSeenMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x004B3A30
void * SetAddInSeenMessage::Clone()
{
    return new SetAddInSeenMessage(*this);
}
