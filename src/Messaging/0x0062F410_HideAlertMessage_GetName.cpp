// Candidate for 0x0062F410 HideAlertMessage::GetName. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class HideAlertMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0062F410
void * HideAlertMessage::GetName()
{
    static std::wstring s_name(L"HideAlertMessage");
    return &s_name;
}
