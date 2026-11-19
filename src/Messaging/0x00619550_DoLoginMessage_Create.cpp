// Candidate for 0x00619550 DoLoginMessage::Create.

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

class DoLoginMessage : public Messages::Message {
public:
    DoLoginMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00619550
void * __cdecl DoLoginMessage_Create()
{
    return new DoLoginMessage();
}
