// Candidate for 0x004B3640 BuyDownloadMessage::GetName.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t* ptr;
    unsigned int len;
    unsigned int cap;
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

class BuyDownloadMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    std::wstring name;
};

// FUNCTION: 0x004B3640
void * BuyDownloadMessage::GetName()
{
    static std::wstring s_name(L"BuyDownloadMessage");
    return &s_name;
}
