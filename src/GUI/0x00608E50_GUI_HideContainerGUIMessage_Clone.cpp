// Candidate for 0x00608E50 GUI::HideContainerGUIMessage::Clone.

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class HideContainerGUIMessage : public Messages::Message {
public:
    HideContainerGUIMessage() : Messages::Message() {}
    HideContainerGUIMessage(const HideContainerGUIMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static Messages::Message* Create();
};
}

// FUNCTION: 0x00608E50
void* GUI::HideContainerGUIMessage::Clone()
{
    return new HideContainerGUIMessage(*this);
}
