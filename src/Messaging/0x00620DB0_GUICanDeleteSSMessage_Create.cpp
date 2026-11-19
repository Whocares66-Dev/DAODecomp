#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class GUICanDeleteSSMessage : public Messages::Message {
public:
    GUICanDeleteSSMessage() : Messages::Message() {
        flag4 = 0;
    }
    GUICanDeleteSSMessage(const GUICanDeleteSSMessage& other) : Messages::Message(other) {
        flag4 = other.flag4;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x00620DB0
void* GUICanDeleteSSMessage::Create()
{
    return new GUICanDeleteSSMessage();
}
