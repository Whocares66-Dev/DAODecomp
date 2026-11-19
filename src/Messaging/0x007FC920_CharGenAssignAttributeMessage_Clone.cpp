// Candidate for 0x007FC920 CharGenAssignAttributeMessage::Clone.

void* operator_new(unsigned int size);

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
}

class CharGenAssignAttributeMessage : public Messages::Message {
public:
    CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage& other)
        : Messages::Message(other), field4(other.field4), field8(other.field8), fieldC(other.fieldC) {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    int field8;
    int fieldC;
};

// FUNCTION: 0x007FC920
void* CharGenAssignAttributeMessage::Clone()
{
    return new CharGenAssignAttributeMessage(*this);
}
