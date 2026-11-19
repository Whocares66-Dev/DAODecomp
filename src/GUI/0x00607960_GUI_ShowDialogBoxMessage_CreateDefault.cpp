// Candidate for 0x00607960 GUI::ShowDialogBoxMessage::CreateDefault.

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
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class ShowDialogBoxMessage : public Messages::Message {
public:
    ShowDialogBoxMessage() : Messages::Message() {}
    static void* CreateDefault();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

// FUNCTION: 0x00607960
void* GUI::ShowDialogBoxMessage::CreateDefault()
{
    return new ShowDialogBoxMessage;
}
