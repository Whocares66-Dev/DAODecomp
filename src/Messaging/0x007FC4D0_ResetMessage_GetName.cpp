// Candidate for 0x007FC4D0 ResetMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class ResetMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

// FUNCTION: 0x007FC4D0
void* ResetMessage::GetName()
{
    static std::wstring s_name(L"ResetMessage");
    return &s_name;
}
