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

class PartyPlotItemsChangedMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

int __cdecl atexit(void (__cdecl *func)(void));
void __cdecl FUN_00ad7850();

// FUNCTION: 0x00730A90
void* PartyPlotItemsChangedMessage::GetName()
{
    static std::wstring s_name(L"PartyPlotItemsChangedMessage");
    return &s_name;
}
