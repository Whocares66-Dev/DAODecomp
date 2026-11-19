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

namespace GUI {
class ShowJournalGUIMessage : public Messages::Message {
public:
    ShowJournalGUIMessage() {}
    ShowJournalGUIMessage(const ShowJournalGUIMessage& other) : Messages::Message(other) {}
    static Messages::Message * Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
};
}

// FUNCTION: 0x00608600
void * GUI::ShowJournalGUIMessage::Clone()
{
    return new GUI::ShowJournalGUIMessage(*this);
}
