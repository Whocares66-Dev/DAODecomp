namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class HideJournalGUIMessage : public Messages::Message {
public:
    static Messages::Message* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

// FUNCTION: 0x006070E0
Messages::Message* GUI::HideJournalGUIMessage::Create()
{
    return new HideJournalGUIMessage();
}
