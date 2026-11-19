// Candidate for 0x007749C0 Messages::Message::Read_UInt. Check: python tools/daocheck.py <this file>

class StreamStandIn {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(void* p);
};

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
    int unk4;
};
}

// FUNCTION: 0x007749C0
void Messages::Message::Read_UInt(void* stream)
{
    ((StreamStandIn*)stream)->vf20(&unk4);
}
