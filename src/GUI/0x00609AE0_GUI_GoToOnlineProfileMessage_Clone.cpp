namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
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
    static int s_instanceCount;
};
}

namespace GUI {
class GoToOnlineProfileMessage : public Messages::Message {
public:
    GoToOnlineProfileMessage() : Messages::Message() {}
    GoToOnlineProfileMessage(const GoToOnlineProfileMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static GoToOnlineProfileMessage* CreateDefault();
};
}

// FUNCTION: 0x00609AE0
void * GUI::GoToOnlineProfileMessage::Clone()
{
    return new GoToOnlineProfileMessage(*this);
}
