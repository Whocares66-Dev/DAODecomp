#pragma once

#include <new>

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
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
}

class OpenStoreMessage : public Messages::Message {
public:
    virtual void* GetType();  // override slot 0, matched, 0x0064DCF0
    virtual void* Clone();  // override slot 1, matched, 0x00652780
    virtual void* InitType();  // override slot 2, matched, 0x0064DD20
    virtual void Read_UInt(void* stream);
    virtual void* GetName();  // new slot 6, matched, 0x006527F0
    static Messages::ClassInfo s_classInfo;
    OpenStoreMessage(const OpenStoreMessage& other) : Messages::Message(other) {}
    struct GetType {
        static unsigned int s_guard;
    };
};
