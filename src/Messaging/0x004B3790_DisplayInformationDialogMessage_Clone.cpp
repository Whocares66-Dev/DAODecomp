// Candidate for 0x004B3790 DisplayInformationDialogMessage::Clone.
#include <new>

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class DisplayInformationDialogMessage : public Messages::Message {
public:
    DisplayInformationDialogMessage(const DisplayInformationDialogMessage& other)
        : Messages::Message(other) {
        field4 = other.field4;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    int field4;
};

// FUNCTION: 0x004B3790
void * DisplayInformationDialogMessage::Clone()
{
    return new DisplayInformationDialogMessage(*this);
}
