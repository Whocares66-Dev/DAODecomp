// Candidate for 0x00608BF0 GUI::HideCharGenGUIMessage::Clone.

void* operator new(unsigned int size);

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
class HideCharGenGUIMessage : public Messages::Message {
public:
    HideCharGenGUIMessage() : Messages::Message() {}
    HideCharGenGUIMessage(const HideCharGenGUIMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static HideCharGenGUIMessage* Create();
};
}

// FUNCTION: 0x00608BF0
void* GUI::HideCharGenGUIMessage::Clone()
{
    return new HideCharGenGUIMessage(*this);
}
