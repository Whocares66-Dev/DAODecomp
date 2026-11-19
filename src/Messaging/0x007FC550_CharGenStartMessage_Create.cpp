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
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class CharGenStartMessage : public Messages::GameMessage {
public:
    CharGenStartMessage() {
        unk4 = 0;
        unk8 = 0;
    }
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();
    unsigned int unk4;
    unsigned int unk8;
};

// FUNCTION: 0x007FC550
void* CharGenStartMessage::Create()
{
    CharGenStartMessage* result = 0;
    CharGenStartMessage* p = new CharGenStartMessage();
    result = p;
    return result;
}
