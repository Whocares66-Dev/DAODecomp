#include <new>

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class SetSaveLoadModeMessage : public Messages::GameMessage {
public:
    SetSaveLoadModeMessage() : Messages::GameMessage() {
        unk4 = 0;
    }
    SetSaveLoadModeMessage(const SetSaveLoadModeMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    static void* Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    int unk4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00777AE0
void* SetSaveLoadModeMessage::Create()
{
    return new SetSaveLoadModeMessage();
}
