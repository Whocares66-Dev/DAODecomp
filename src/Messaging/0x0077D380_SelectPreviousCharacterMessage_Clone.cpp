// Candidate for 0x0077D380 SelectPreviousCharacterMessage::Clone.
#include <new>

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SelectPreviousCharacterMessage : public Messages::Message {
public:
    SelectPreviousCharacterMessage() {}
    SelectPreviousCharacterMessage(const SelectPreviousCharacterMessage& other) : Messages::Message(other) {}
    static void * Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077D380
void * SelectPreviousCharacterMessage::Clone()
{
    Messages::Message* p = new SelectPreviousCharacterMessage(*this);
    return p;
}
