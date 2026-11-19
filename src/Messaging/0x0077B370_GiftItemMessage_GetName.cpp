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

class GiftItemMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
};

// FUNCTION: 0x0077B370
void* GiftItemMessage::GetName()
{
    static std::wstring s_name(L"GiftItemMessage");
    return &s_name;
}
