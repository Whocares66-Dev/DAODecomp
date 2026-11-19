// Candidate for 0x00621740 DeleteSelectedScreenshotsMessage::GetName.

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
};
}

class DeleteSelectedScreenshotsMessage : public Messages::Message {
public:
    DeleteSelectedScreenshotsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

// FUNCTION: 0x00621740
void* DeleteSelectedScreenshotsMessage::GetName()
{
    static std::wstring s_name(L"DeleteSelectedScreenshotsMessage");
    return &s_name;
}
