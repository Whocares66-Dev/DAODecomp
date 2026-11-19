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
};
}

class SelectedGUICharacterChangedMessage : public Messages::Message {
public:
    SelectedGUICharacterChangedMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00730F50
void* SelectedGUICharacterChangedMessage::GetName()
{
    static std::wstring s_name(L"SelectedGUICharacterChangedMessage");
    return &s_name;
}
