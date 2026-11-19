// Candidate for 0x007757D0 SetClientOptionMessage::SetClientOptionMessage(const SetClientOptionMessage&).

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int unk[7];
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
    virtual void Read(void* stream);
};
}

class SetClientOptionMessage : public Messages::Message {
public:
    SetClientOptionMessage();
    SetClientOptionMessage(const SetClientOptionMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetClientOptionMessage();
    virtual void Read(void* stream);
    std::wstring name;
    std::wstring value;
};

// FUNCTION: 0x007757D0
SetClientOptionMessage::SetClientOptionMessage(const SetClientOptionMessage& other)
    : Messages::Message(other), name(other.name), value(other.value)
{
}
