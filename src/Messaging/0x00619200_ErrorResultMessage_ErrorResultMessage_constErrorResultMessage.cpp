namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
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
};

// FUNCTION: 0x00619200
ErrorResultMessage::ErrorResultMessage(const ErrorResultMessage& other)
    : Messages::Message(other), field_0x4(other.field_0x4), text(other.text)
{
}
