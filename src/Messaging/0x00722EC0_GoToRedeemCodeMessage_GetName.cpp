// Candidate for 0x00722EC0 GoToRedeemCodeMessage::GetName.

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
    virtual void Read_UInt(void* stream);
};
}

class GoToRedeemCodeMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00722EC0
void * GoToRedeemCodeMessage::GetName()
{
    static std::wstring s_name(L"GoToRedeemCodeMessage");
    return &s_name;
}
