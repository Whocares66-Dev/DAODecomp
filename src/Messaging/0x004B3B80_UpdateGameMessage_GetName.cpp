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
    virtual void Read_UInt(void*stream);
    // sizeof = 0x4
};
}

class UpdateGameMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

int __cdecl atexit(void (__cdecl *func)(void));

// FUNCTION: 0x004B3B80
void * UpdateGameMessage::GetName()
{
    static std::wstring s_name(L"UpdateGameMessage");
    return &s_name;
}
