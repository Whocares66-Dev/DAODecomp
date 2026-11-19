// Candidate for 0x00605B30 GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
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
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~GoToGuiWithFollowerMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    std::wstring name;
    int unk20;
};
}

// FUNCTION: 0x00605B30
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage()
{
    unk20 = 0;
}
