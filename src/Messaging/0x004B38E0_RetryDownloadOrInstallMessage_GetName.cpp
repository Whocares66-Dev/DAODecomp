// Candidate for 0x004B38E0 RetryDownloadOrInstallMessage::GetName.

struct ClassInfoRecord {
    void* unk0;
    void* parent;
};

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
    static ClassInfoRecord s_classInfo;
};
}

class RetryDownloadOrInstallMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfoRecord s_classInfo;
};

// FUNCTION: 0x004B38E0
void * RetryDownloadOrInstallMessage::GetName()
{
    static std::wstring s_name(L"RetryDownloadOrInstallMessage");
    return &s_name;
}
