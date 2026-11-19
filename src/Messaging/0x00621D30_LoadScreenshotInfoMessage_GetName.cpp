// Candidate for 0x00621D30 LoadScreenshotInfoMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class LoadScreenshotInfoMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x00621D30
void* LoadScreenshotInfoMessage::GetName()
{
    static std::wstring s_name(L"LoadScreenshotInfoMessage");
    return &s_name;
}
