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
class ShowDialogBoxMessage : public Messages::Message {
public:
    ShowDialogBoxMessage() : Messages::Message() {}
    static void* CreateDefault();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

// FUNCTION: 0x00609DD0
void* GUI::ShowDialogBoxMessage::GetName()
{
    static std::wstring s_name(L"ShowDialogBoxMessage");
    return &s_name;
}
