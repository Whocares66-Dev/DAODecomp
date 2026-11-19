// Candidate for 0x00778130 UsePlotActionMessage::Create.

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
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class UsePlotActionMessage : public Messages::GameMessage {
public:
    UsePlotActionMessage() : unk4(0) {
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
    static void * Create();
};

// FUNCTION: 0x00778130
void * UsePlotActionMessage::Create()
{
    return new UsePlotActionMessage();
}
