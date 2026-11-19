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
class GameMessage : public Message {
public:
};
}

class PerformAbilityOnTargetUnderCursorMessage : public Messages::GameMessage {
public:
    PerformAbilityOnTargetUnderCursorMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x0077E810
void * PerformAbilityOnTargetUnderCursorMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityOnTargetUnderCursorMessage");
    return &s_name;
}
