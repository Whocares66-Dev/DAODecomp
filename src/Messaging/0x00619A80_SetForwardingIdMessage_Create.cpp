namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[5];
};
}

namespace Messages {
class Message {
public:
    Message();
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
    virtual ~SetForwardingIdMessage();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    std::wstring name;
    int unk18[2];
    static void * Create();
};

// FUNCTION: 0x00619A80
void * SetForwardingIdMessage::Create()
{
    return new SetForwardingIdMessage();
}
