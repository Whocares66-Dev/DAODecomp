// Candidate for 0x006071A0 GUI::HideConversationGUIMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
}

namespace GUI {
class HideConversationGUIMessage : public Messages::Message {
public:
    HideConversationGUIMessage() {}
    static Messages::Message* Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void InitType();
};
}

// FUNCTION: 0x006071A0
Messages::Message* GUI::HideConversationGUIMessage::Create()
{
    return new HideConversationGUIMessage();
}
