// Candidate for 0x004D2080 Messages::Message::Message_copy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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
    Message(const Message& other);
    static int s_instanceCount;
};
}

// FUNCTION: 0x004D2080
Messages::Message::Message(const Message& other)
{
    ++s_instanceCount;
}
