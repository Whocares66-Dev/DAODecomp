namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void* GetName();
};
}

class PerformUseObjectMessage : public Messages::GameMessage {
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

// FUNCTION: 0x0077D070
void * PerformUseObjectMessage::GetName()
{
    static std::wstring s_name(L"PerformUseObjectMessage");
    return &s_name;
}
