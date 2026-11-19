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

class DropItemMessage : public Messages::GameMessage {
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
    unsigned int field4;
};

// FUNCTION: 0x0077CB20
void * DropItemMessage::GetName()
{
    static std::wstring s_name(L"DropItemMessage");
    return &s_name;
}
