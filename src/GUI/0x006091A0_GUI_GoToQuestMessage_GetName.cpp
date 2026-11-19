namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& source);
    wstring(const wchar_t* s);
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

namespace GUI {
class GoToQuestMessage : public Messages::Message {
public:
    GoToQuestMessage();
    GoToQuestMessage(const GoToQuestMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToQuestMessage() {}
    virtual void Read(void* ar);
    static void* CreateDefault();
    std::wstring text;
    int pad2[1];
    unsigned char flag;
};
}

// FUNCTION: 0x006091A0
void* GUI::GoToQuestMessage::GetName()
{
    static std::wstring s_name(L"GoToQuestMessage");
    return &s_name;
}
