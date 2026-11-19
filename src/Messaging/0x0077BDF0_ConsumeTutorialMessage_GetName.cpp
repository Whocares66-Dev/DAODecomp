// Candidate for 0x0077BDF0 ConsumeTutorialMessage::GetName.

namespace std {
struct wstring {
    int pad[7];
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
    virtual void Read_UInt(void* stream);
};
}

class ConsumeTutorialMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x0077BDF0
void* ConsumeTutorialMessage::GetName()
{
    static std::wstring s_name(L"ConsumeTutorialMessage");
    return &s_name;
}
