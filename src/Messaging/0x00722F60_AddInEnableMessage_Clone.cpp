// Candidate for 0x00722F60 AddInEnableMessage::Clone.
#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
    static ClassInfo s_classInfo;
};
}

void* operator_new(unsigned int size);

class AddInEnableMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    AddInEnableMessage(const AddInEnableMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    int unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x00722F60
void* AddInEnableMessage::Clone()
{
    return new AddInEnableMessage(*this);
}
