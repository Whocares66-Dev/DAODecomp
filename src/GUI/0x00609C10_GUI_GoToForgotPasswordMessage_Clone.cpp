namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GoToForgotPasswordMessage : public Messages::Message {
public:
    GoToForgotPasswordMessage() : Messages::Message() {}
    GoToForgotPasswordMessage(const GoToForgotPasswordMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
};
}

// FUNCTION: 0x00609C10
void* GUI::GoToForgotPasswordMessage::Clone()
{
    return new GoToForgotPasswordMessage(*this);
}
