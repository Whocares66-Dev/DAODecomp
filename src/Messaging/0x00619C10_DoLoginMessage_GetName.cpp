namespace std {
struct wstring {
    char pad0[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

struct ClassInfo {
    int unk0;
    void* parent;
};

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
    static ClassInfo s_classInfo;
};
}

class DoLoginMessage : public Messages::Message {
public:
    DoLoginMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00619C10
void * DoLoginMessage::GetName()
{
    static std::wstring s_name(L"DoLoginMessage");
    return &s_name;
}
