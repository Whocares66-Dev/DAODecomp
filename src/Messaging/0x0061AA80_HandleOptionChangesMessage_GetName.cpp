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

class HandleOptionChangesMessage : public Messages::Message {
public:
    HandleOptionChangesMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};

// FUNCTION: 0x0061AA80
void* HandleOptionChangesMessage::GetName()
{
    static std::wstring s_name(L"HandleOptionChangesMessage");
    return &s_name;
}
