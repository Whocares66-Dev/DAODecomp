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
    ShowDialogBoxMessage(const ShowDialogBoxMessage& other) : Messages::Message(other) {}
    ShowDialogBoxMessage() : Messages::Message() {}
    static void* CreateDefault();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

// FUNCTION: 0x00609D40
void* GUI::ShowDialogBoxMessage::Clone()
{
    return new ShowDialogBoxMessage(*this);
}
