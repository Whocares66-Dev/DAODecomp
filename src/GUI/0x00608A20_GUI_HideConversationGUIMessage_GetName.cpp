namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class HideConversationGUIMessage : public Messages::Message {
public:
    HideConversationGUIMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void InitType();
};
}

// FUNCTION: 0x00608A20
void * GUI::HideConversationGUIMessage::GetName()
{
    static std::wstring s_name(L"HideConversationGUIMessage");
    return &s_name;
}
