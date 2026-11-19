// Candidate for 0x007780C0 CharGenUpdateBeardMessage::Create.
#include <new>

namespace Messages {
class GameMessage {
public:
};

class Message : public GameMessage {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

class CharGenUpdateBeardMessage : public Messages::Message {
public:
    CharGenUpdateBeardMessage() { unk4 = 0; }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);

    float unk4;
    static void * Create();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x007780C0
void * CharGenUpdateBeardMessage::Create()
{
    return new CharGenUpdateBeardMessage();
}
