namespace Messages {
class Message {
public:
    Message();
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
    static void* Create();
};

// FUNCTION: 0x00730730
void* PartyPlotItemsChangedMessage::Create()
{
    return new PartyPlotItemsChangedMessage();
}
