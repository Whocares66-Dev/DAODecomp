namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ErrorResultMessage : public Messages::Message {
public:
    ErrorResultMessage();
    ErrorResultMessage(const ErrorResultMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);

    int field_0x4;
    std::wstring text;
    int unkPad[6];
    static void * Create();
};

// FUNCTION: 0x0061A950
void * ErrorResultMessage::GetName()
{
    static std::wstring s_name(L"ErrorResultMessage");
    return &s_name;
}
