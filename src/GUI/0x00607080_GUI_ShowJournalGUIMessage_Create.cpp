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

namespace GUI {
class ShowJournalGUIMessage : public Messages::Message {
public:
    ShowJournalGUIMessage() {}
    static Messages::Message * Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
};
}

// FUNCTION: 0x00607080
Messages::Message * GUI::ShowJournalGUIMessage::Create()
{
    return new GUI::ShowJournalGUIMessage();
}
