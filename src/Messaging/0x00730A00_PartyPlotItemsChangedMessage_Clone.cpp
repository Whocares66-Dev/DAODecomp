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

class PartyPlotItemsChangedMessage : public Messages::Message {
public:
    PartyPlotItemsChangedMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

// FUNCTION: 0x00730A00
void* PartyPlotItemsChangedMessage::Clone()
{
    return new PartyPlotItemsChangedMessage(*this);
}
