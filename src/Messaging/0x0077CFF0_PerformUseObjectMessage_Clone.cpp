namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

class PerformUseObjectMessage : public Messages::Message {
public:
    PerformUseObjectMessage(const PerformUseObjectMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int field4;
    int field8;
    int fieldC;
};

// FUNCTION: 0x0077CFF0
void * PerformUseObjectMessage::Clone()
{
    return new PerformUseObjectMessage(*this);
}

inline PerformUseObjectMessage::PerformUseObjectMessage(const PerformUseObjectMessage& other)
    : Messages::Message(other)
{
    field4 = other.field4;
    field8 = other.field8;
    fieldC = other.fieldC;
}
