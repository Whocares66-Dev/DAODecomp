// Candidate for 0x00605AC0 GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage (copy ctor).

namespace std {
struct wstring {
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
class GoToJournalPRCTabMessage : public Messages::Message {
public:
    GoToJournalPRCTabMessage();
    GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    std::wstring name;
};
}

// FUNCTION: 0x00605AC0
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage& other)
    : Messages::Message(other), name(other.name)
{
}
