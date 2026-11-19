#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class CharGenStartMessage : public Messages::GameMessage {
public:
    CharGenStartMessage(const CharGenStartMessage& other) : Messages::GameMessage(other) {
        field4 = other.field4;
        field8 = other.field8;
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
    int field4;
    int field8;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x007FC830
void* CharGenStartMessage::Clone()
{
    return new CharGenStartMessage(*this);
}
