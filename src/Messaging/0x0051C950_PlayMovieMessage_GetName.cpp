namespace std {
struct wstring {
    int unk[7];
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
    virtual void Read_UInt(void*stream);
};
}

class PlayMovieMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void*stream);
    std::wstring movieName;
    int unk18[2];
};

// FUNCTION: 0x0051C950
void * PlayMovieMessage::GetName()
{
    static std::wstring s_name(L"PlayMovieMessage");
    return &s_name;
}
