namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

class PerformSecondaryActionOnTargetMessage : public Messages::GameMessage {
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

// FUNCTION: 0x00779CA0
void* PerformSecondaryActionOnTargetMessage::GetName()
{
    static unsigned int s_guard;
    static std::wstring s_name(L"PerformSecondaryActionOnTargetMessage");
    return &s_name;
}
