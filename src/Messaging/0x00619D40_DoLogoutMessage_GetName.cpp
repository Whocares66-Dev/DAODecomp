// Candidate for 0x00619D40 DoLogoutMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
    // sizeof = 0x4
};
}

class DoLogoutMessage : public Messages::Message {
public:
    DoLogoutMessage() {}
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00619D40
void * DoLogoutMessage::GetName()
{
    static std::wstring s_name(L"DoLogoutMessage");
    return &s_name;
}
