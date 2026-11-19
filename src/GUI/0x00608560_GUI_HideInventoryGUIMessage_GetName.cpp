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
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual ~Message();
};
}

namespace GUI {
class HideInventoryGUIMessage : public Messages::Message {
public:
    HideInventoryGUIMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};
}

// FUNCTION: 0x00608560
void* GUI::HideInventoryGUIMessage::GetName()
{
    static std::wstring s_name(L"HideInventoryGUIMessage");
    return &s_name;
}
