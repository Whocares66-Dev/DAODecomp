// Candidate for 0x0077DD90 MakeDonationMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void * GetType() = 0;
};
}

class MakeDonationMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x0077DD90
void * MakeDonationMessage::GetName()
{
    static std::wstring s_name(L"MakeDonationMessage");
    return &s_name;
}
