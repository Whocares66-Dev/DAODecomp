#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
    static int s_instanceCount;
};
}

class UpdatePortraitMessage : public Messages::Message {
public:
    UpdatePortraitMessage(const UpdatePortraitMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0060A5A0
void * UpdatePortraitMessage::Clone()
{
    return new UpdatePortraitMessage(*this);
}
