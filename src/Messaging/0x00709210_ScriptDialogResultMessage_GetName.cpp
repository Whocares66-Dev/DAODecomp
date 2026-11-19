namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ScriptDialogResultMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void* stream);
};

// FUNCTION: 0x00709210
void* ScriptDialogResultMessage::GetName()
{
    static std::wstring s_name(L"ScriptDialogResultMessage");
    return &s_name;
}
