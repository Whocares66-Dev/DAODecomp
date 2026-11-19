namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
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
class GoToGuiWithFollowerMessage : public Messages::Message {
public:
    GoToGuiWithFollowerMessage();
    GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~GoToGuiWithFollowerMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
    int unk20;
};
}

// FUNCTION: 0x00605B90
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage& other)
    : Messages::Message(other), name(other.name)
{
    unk20 = other.unk20;
}
