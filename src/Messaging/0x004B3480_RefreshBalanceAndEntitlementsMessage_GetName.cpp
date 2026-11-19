namespace std {
struct wstring {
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
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class RefreshBalanceAndEntitlementsMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x004B3480
void * RefreshBalanceAndEntitlementsMessage::GetName()
{
    static std::wstring s_name(L"RefreshBalanceAndEntitlementsMessage");
    return &s_name;
}
