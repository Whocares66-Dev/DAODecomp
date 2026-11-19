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
    static ClassInfo s_classInfo;
};
}

class GUICanDeleteSSMessage : public Messages::Message {
public:
    GUICanDeleteSSMessage(const GUICanDeleteSSMessage& other) : Messages::Message(other) {
        flag4 = other.flag4;
    }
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

// FUNCTION: 0x00621A40
void* GUICanDeleteSSMessage::Clone()
{
    Messages::Message* result = 0;
    result = new GUICanDeleteSSMessage(*this);
    return result;
}
