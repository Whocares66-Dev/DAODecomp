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
    static int s_instanceCount;
};
}

namespace GUI {
class ShowConversationGUIMessage : public Messages::Message {
public:
    ShowConversationGUIMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
};
}

// FUNCTION: 0x006088F0
void* GUI::ShowConversationGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowConversationGUIMessage");
    return &s_name;
}
