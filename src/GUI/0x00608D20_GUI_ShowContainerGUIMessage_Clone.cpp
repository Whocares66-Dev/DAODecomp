// Candidate for 0x00608D20 GUI::ShowContainerGUIMessage::Clone.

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
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void * stream);
    unsigned int container;
    unsigned char canAddItems;
};
}

// FUNCTION: 0x00608D20
void * GUI::ShowContainerGUIMessage::Clone()
{
    return new ShowContainerGUIMessage(*this);
}
