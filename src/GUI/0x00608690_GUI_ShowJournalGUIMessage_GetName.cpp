namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class ShowJournalGUIMessage : public Messages::Message {
public:
    ShowJournalGUIMessage() {}
    static Messages::Message * Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
};
}

// FUNCTION: 0x00608690
void * GUI::ShowJournalGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowJournalGUIMessage");
    return &s_name;
}
