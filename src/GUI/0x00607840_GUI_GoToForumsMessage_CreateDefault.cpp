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
};
}

namespace GUI {
class GoToForumsMessage : public Messages::Message {
public:
    GoToForumsMessage() : Messages::Message() {}
    static void* CreateDefault();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void InitType();
};
}

// FUNCTION: 0x00607840
void* GUI::GoToForumsMessage::CreateDefault()
{
    return new GoToForumsMessage();
}
