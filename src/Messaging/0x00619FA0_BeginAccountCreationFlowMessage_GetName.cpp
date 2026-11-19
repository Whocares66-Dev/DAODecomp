namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

struct ClassInfo {
    void* name;
    ClassInfo* parent;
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

class BeginAccountCreationFlowMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00619FA0
void * BeginAccountCreationFlowMessage::GetName()
{
    static std::wstring s_name(L"BeginAccountCreationFlowMessage");
    return &s_name;
}
