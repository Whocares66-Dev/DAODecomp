// Candidate for 0x00475040 ReConnectMessage::Create. Check: python tools/daocheck.py <this file>

struct ClassInfo {
    int unk0;
    void* parent;
};

void* operator_new(unsigned int size);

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
    static ClassInfo s_classInfo;
};
}

class ReConnectMessage : public Messages::Message {
public:
    ReConnectMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00475040
void * __cdecl ReConnectMessage_Create()
{
    return new ReConnectMessage();
}
