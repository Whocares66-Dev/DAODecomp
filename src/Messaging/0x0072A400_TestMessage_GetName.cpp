// Candidate for 0x0072A400 TestMessage::GetName.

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
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class TestMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0072A400
void* TestMessage::GetName()
{
    static std::wstring s_name(L"TestMessage");
    return &s_name;
}
