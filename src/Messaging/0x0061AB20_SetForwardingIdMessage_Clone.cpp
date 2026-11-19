namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[5];
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
}

class SetForwardingIdMessage : public Messages::Message {
public:
    SetForwardingIdMessage();
    SetForwardingIdMessage(const SetForwardingIdMessage& other);
    virtual ~SetForwardingIdMessage();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    std::wstring name;
    int unk18[2];
};

// FUNCTION: 0x0061AB20
void * SetForwardingIdMessage::Clone()
{
    return new SetForwardingIdMessage(*this);
}
