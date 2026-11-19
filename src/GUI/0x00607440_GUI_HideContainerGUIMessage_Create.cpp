// Candidate for 0x00607440 GUI::HideContainerGUIMessage::Create.

namespace Messages {
class Message {
public:
    Message();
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
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static Messages::Message* Create();
};
}

// FUNCTION: 0x00607440
Messages::Message* GUI::HideContainerGUIMessage::Create()
{
    return new HideContainerGUIMessage();
}
