#pragma once

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;

};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
}

class EquipmentChangedMessage : public Messages::Message {
public:
    virtual void * GetType();  // override slot 0, matched, 0x007B1E10
    virtual void * Clone();  // override slot 1, matched, 0x007B1E40
    virtual void * InitType();  // override slot 2, matched, 0x007B1EB0
    virtual void * GetName();  // new slot 6, matched, 0x007B1ED0
    static Messages::ClassInfo s_classInfo;
    EquipmentChangedMessage(const EquipmentChangedMessage& other) : Messages::Message(other) {}
    struct GetType {
        static unsigned int s_guard;
    };
};


