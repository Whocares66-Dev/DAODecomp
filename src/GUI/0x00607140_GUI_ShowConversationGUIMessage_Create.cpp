// Candidate for 0x00607140 GUI::ShowConversationGUIMessage::Create.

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
class ShowConversationGUIMessage : public Messages::Message {
public:
    ShowConversationGUIMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00607140
Messages::Message* GUI::ShowConversationGUIMessage::Create()
{
    return new ShowConversationGUIMessage();
}
