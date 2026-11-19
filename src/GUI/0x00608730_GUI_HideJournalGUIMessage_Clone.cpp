namespace Messages {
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

// FUNCTION: 0x00608730
void* GUI::HideJournalGUIMessage::Clone()
{
    return new HideJournalGUIMessage(*this);
}
