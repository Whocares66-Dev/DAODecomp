// Candidate for 0x004B2FC0 InstallContentMessage::Create. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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
};
}

class InstallContentMessage : public Messages::Message {
public:
    InstallContentMessage() { flag4 = 0; }
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    unsigned char flag4;
};

// FUNCTION: 0x004B2FC0
void * InstallContentMessage::Create()
{
    return new InstallContentMessage();
}

