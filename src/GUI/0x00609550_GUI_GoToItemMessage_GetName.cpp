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
class GoToItemMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    static Messages::ClassInfo s_classInfo;
    int field4;
};
}

// FUNCTION: 0x00609550
void* GUI::GoToItemMessage::GetName()
{
    static std::wstring s_name(L"GoToItemMessage");
    return &s_name;
}
