namespace std {
struct wstring {
    wstring(const wstring& source);
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class HideFullScreenGUIMessage : public Messages::Message {
public:
    HideFullScreenGUIMessage() {}
    HideFullScreenGUIMessage(const HideFullScreenGUIMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

int __cdecl atexit(void (__cdecl *func)(void));

namespace HideFullScreenGUIMessage_GetName_Statics {}

// FUNCTION: 0x0060A7D0
void * HideFullScreenGUIMessage::GetName()
{
    static std::wstring s_name(L"HideFullScreenGUIMessage");
    return &s_name;
}
