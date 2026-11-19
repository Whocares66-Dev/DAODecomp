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

class ClearNewlyAcquiredFlagMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00731080
void* ClearNewlyAcquiredFlagMessage::GetName()
{
    static std::wstring s_name(L"ClearNewlyAcquiredFlagMessage");
    return &s_name;
}
