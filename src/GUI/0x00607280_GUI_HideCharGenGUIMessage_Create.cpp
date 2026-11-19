// Candidate for 0x00607280 GUI::HideCharGenGUIMessage::Create.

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
    static int s_instanceCount;
};
}

namespace GUI {
class HideCharGenGUIMessage : public Messages::Message {
public:
    HideCharGenGUIMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static HideCharGenGUIMessage* Create();
};
}

// FUNCTION: 0x00607280
GUI::HideCharGenGUIMessage* GUI::HideCharGenGUIMessage::Create()
{
    return new HideCharGenGUIMessage();
}
