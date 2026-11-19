#include <new>

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class GUICursorScrollUpMessage : public Messages::Message {
public:
    GUICursorScrollUpMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

// FUNCTION: 0x0077ABF0
void * GUICursorScrollUpMessage::Clone()
{
    return new GUICursorScrollUpMessage(*this);
}
