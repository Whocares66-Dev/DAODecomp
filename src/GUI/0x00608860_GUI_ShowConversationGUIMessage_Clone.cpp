// Candidate for 0x00608860 GUI::ShowConversationGUIMessage::Clone.

void* operator_new(unsigned int size);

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
class ShowConversationGUIMessage : public Messages::Message {
public:
    ShowConversationGUIMessage() : Messages::Message() {}
    ShowConversationGUIMessage(const ShowConversationGUIMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
};
}

// FUNCTION: 0x00608860
void* GUI::ShowConversationGUIMessage::Clone()
{
    return new ShowConversationGUIMessage(*this);
}
