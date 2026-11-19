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

class RetrieveAchievementListMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00620FF0
void * RetrieveAchievementListMessage::GetName()
{
    static unsigned int s_guard;
    static std::wstring s_name(L"RetrieveAchievementListMessage");
    return &s_name;
}
