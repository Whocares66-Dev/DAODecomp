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

class UpdatePaperDollFromSeededCharacterMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x007FBF00
void * UpdatePaperDollFromSeededCharacterMessage::GetName()
{
    static std::wstring s_name(L"UpdatePaperDollFromSeededCharacterMessage");
    return &s_name;
}
