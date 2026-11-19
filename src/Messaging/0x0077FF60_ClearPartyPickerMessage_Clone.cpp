namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ClearPartyPickerMessage : public Messages::Message {
public:
    ClearPartyPickerMessage() {}
    ClearPartyPickerMessage(const ClearPartyPickerMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0077FF60
void * ClearPartyPickerMessage::Clone()
{
    return new ClearPartyPickerMessage(*this);
}
