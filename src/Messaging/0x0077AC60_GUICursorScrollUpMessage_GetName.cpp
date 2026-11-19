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
}

class GUICursorScrollUpMessage : public Messages::Message {
public:
    GUICursorScrollUpMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

extern "C" int atexit(void (__cdecl *func)(void));
void FUN_00AD7FC0();

// FUNCTION: 0x0077AC60
void * GUICursorScrollUpMessage::GetName()
{
    static std::wstring s_name(L"GUICursorScrollUpMessage");
    return &s_name;
}
