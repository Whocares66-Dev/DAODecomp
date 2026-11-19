namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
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
class GoToOnlineProfileMessage : public Messages::Message {
public:
    GoToOnlineProfileMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static GoToOnlineProfileMessage* CreateDefault();
};
}

// FUNCTION: 0x006078A0
GUI::GoToOnlineProfileMessage* GUI::GoToOnlineProfileMessage::CreateDefault()
{
    return new GoToOnlineProfileMessage();
}
