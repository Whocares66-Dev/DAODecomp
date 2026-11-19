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

class LoadModuleSkipUnauthorizedMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x005D6280
void * LoadModuleSkipUnauthorizedMessage::GetName()
{
    static std::wstring s_name(L"LoadModuleSkipUnauthorizedMessage");
    return (void*)&s_name;
}
