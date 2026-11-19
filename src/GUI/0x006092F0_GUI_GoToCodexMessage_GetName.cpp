namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[4];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    std::wstring text;
};
}

// FUNCTION: 0x006092F0
void* GUI::GoToCodexMessage::GetName()
{
    static std::wstring s_name(L"GoToCodexMessage");
    return &s_name;
}
