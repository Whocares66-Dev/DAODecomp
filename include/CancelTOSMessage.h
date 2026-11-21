#pragma once

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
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

class CancelTOSMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
    CancelTOSMessage() {}
    CancelTOSMessage(const CancelTOSMessage& other) : Messages::Message(other) {}
    static void * Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
