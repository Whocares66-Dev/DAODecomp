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

class UnselectAllScreenshotsMessage : public Messages::Message {
public:
    UnselectAllScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

// FUNCTION: 0x00621870
void* UnselectAllScreenshotsMessage::GetName()
{
    static std::wstring s_name(L"UnselectAllScreenshotsMessage");
    return &s_name;
}
