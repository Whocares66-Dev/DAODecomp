// Candidate for 0x005D4930 GUIDialogResultMessage::GUIDialogResultMessage(const GUIDialogResultMessage&).

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class GUIDialogResultMessage : public Messages::Message {
public:
    GUIDialogResultMessage();
    GUIDialogResultMessage(const GUIDialogResultMessage& other);
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    int unk4;
    std::wstring text;
};

// FUNCTION: 0x005D4930
GUIDialogResultMessage::GUIDialogResultMessage(const GUIDialogResultMessage& other)
    : Messages::Message(other), unk4(other.unk4), text(other.text)
{
}
