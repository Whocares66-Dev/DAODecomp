// Candidate for 0x007769F0 MakeDonationMessage::Create.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual ~Message();
};
class GameMessage : public Message {
public:
};
}

class MakeDonationMessage : public Messages::GameMessage {
public:
    MakeDonationMessage() { unk4 = 0; }
    static void * Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x007769F0
void * MakeDonationMessage::Create()
{
    return new MakeDonationMessage();
}
