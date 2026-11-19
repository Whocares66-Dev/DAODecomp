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
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class HideCharGenGUIMessage : public Messages::Message {
public:
    HideCharGenGUIMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static HideCharGenGUIMessage* Create();
};
}

// FUNCTION: 0x00608C80
void * GUI::HideCharGenGUIMessage::GetName()
{
    static std::wstring s_name(L"HideCharGenGUIMessage");
    return &s_name;
}
