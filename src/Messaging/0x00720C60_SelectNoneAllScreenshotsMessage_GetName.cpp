// Candidate for 0x00720C60 SelectNoneAllScreenshotsMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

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
};
}

class SelectNoneAllScreenshotsMessage : public Messages::Message {
public:
    SelectNoneAllScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00720C60
void* SelectNoneAllScreenshotsMessage::GetName()
{
    static std::wstring s_name(L"SelectNoneAllScreenshotsMessage");
    return &s_name;
}
