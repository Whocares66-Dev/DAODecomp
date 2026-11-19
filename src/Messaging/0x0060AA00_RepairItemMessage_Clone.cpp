// Candidate for 0x0060AA00 RepairItemMessage::Clone.

#include <new>

void* operator_new(unsigned int size);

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
    virtual void* Pad3();
    virtual ~Message() {}
    virtual void* Pad4();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class RepairItemMessage : public Messages::GameMessage {
public:
    RepairItemMessage(const RepairItemMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    static void* Create();
};

// FUNCTION: 0x0060AA00
void* RepairItemMessage::Clone()
{
    return new RepairItemMessage(*this);
}
