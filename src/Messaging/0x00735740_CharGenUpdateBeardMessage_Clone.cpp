// Candidate for 0x00735740 CharGenUpdateBeardMessage::Clone. Check: python tools/daocheck.py <this file>
#include <new>

void* operator_new(unsigned int size);

namespace Messages {
class GameMessage {
public:
};

class Message : public GameMessage {
public:
    Message();
    Message(const Message& other);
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
    CharGenUpdateBeardMessage();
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
};

// FUNCTION: 0x00735740
void * CharGenUpdateBeardMessage::Clone()
{
    return new CharGenUpdateBeardMessage(*this);
}
