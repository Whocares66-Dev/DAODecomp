// Candidate for 0x007AC920 SavePresetMessage::Clone. Check: python tools/daocheck.py <this file>

#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

void* operator_new(unsigned int size);

class SavePresetMessage : public Messages::GameMessage {
public:
    SavePresetMessage(const SavePresetMessage& other) : Messages::GameMessage(other) {
        field4 = other.field4;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void*stream);
    int field4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x007AC920
void* SavePresetMessage::Clone()
{
    return new SavePresetMessage(*this);
}
