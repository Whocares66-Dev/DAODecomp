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
};
}

namespace GUI {
class GoToForumsMessage : public Messages::Message {
public:
    GoToForumsMessage() : Messages::Message() {}
    GoToForumsMessage(const GoToForumsMessage& other) : Messages::Message(other) {}
    static void* CreateDefault();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void InitType();
};
}

// FUNCTION: 0x006099B0
void* GUI::GoToForumsMessage::Clone()
{
    GoToForumsMessage* p = new GoToForumsMessage(*this);
    return p;
}
