// Candidate for 0x006073C0 GUI::ShowContainerGUIMessage::Create.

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
    virtual void Read_UInt(void * stream);
};
}

namespace GUI {
class ShowContainerGUIMessage : public Messages::Message {
public:
    ShowContainerGUIMessage() : Messages::Message() {
        container = 0;
        canAddItems = 0;
    }
    static Messages::Message* Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void * stream);
    unsigned int container;
    unsigned char canAddItems;
};
}

// FUNCTION: 0x006073C0
Messages::Message* GUI::ShowContainerGUIMessage::Create()
{
    return new ShowContainerGUIMessage();
}
