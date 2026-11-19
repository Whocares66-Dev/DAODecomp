// Candidate for 0x00607900 GUI::GoToForgotPasswordMessage::CreateDefault.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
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
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* __cdecl CreateDefault(void);
};
}

// FUNCTION: 0x00607900
void* __cdecl GUI::GoToForgotPasswordMessage::CreateDefault(void)
{
    return new GoToForgotPasswordMessage();
}
