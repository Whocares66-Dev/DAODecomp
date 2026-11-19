// Candidate for 0x00607F90 GUI::DialogBoxClosedMessage::CreateDefault.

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
class DialogBoxClosedMessage : public Messages::Message {
public:
    DialogBoxClosedMessage() : Messages::Message() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
};
}

// FUNCTION: 0x00607F90
void* GUI::DialogBoxClosedMessage::CreateDefault()
{
    return new DialogBoxClosedMessage();
}
