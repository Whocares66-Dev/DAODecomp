// Candidate for 0x006191A0 ErrorResultMessage::ErrorResultMessage. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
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
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);

    int field_0x4;
    std::wstring text;
};

// FUNCTION: 0x006191A0
ErrorResultMessage::ErrorResultMessage() : field_0x4(0)
{
}
