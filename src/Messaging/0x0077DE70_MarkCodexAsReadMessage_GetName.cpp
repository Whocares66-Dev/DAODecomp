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

class MarkCodexAsReadMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~MarkCodexAsReadMessage();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x0077DE70
void * MarkCodexAsReadMessage::GetName()
{
    static std::wstring s_name(L"MarkCodexAsReadMessage");
    return &s_name;
}
