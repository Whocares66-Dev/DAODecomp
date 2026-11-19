namespace std {
struct wstring {
    wstring(const wchar_t* s);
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
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GoToForgotPasswordMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
};
}

// FUNCTION: 0x00609CA0
void* GUI::GoToForgotPasswordMessage::GetName()
{
    static std::wstring s_name(L"GoToForgotPasswordMessage");
    return &s_name;
}
