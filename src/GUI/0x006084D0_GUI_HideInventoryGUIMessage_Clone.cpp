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
class HideInventoryGUIMessage : public Messages::Message {
public:
    HideInventoryGUIMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

// FUNCTION: 0x006084D0
void* GUI::HideInventoryGUIMessage::Clone()
{
    return new HideInventoryGUIMessage(*this);
}
