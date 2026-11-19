// Candidate for 0x00608990 GUI::HideConversationGUIMessage::Clone.
#include <new>

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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
    HideConversationGUIMessage(const HideConversationGUIMessage& other) : Messages::Message(other) {}
    static Messages::Message* Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void InitType();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00608990
void * GUI::HideConversationGUIMessage::Clone()
{
    return new GUI::HideConversationGUIMessage(*this);
}
