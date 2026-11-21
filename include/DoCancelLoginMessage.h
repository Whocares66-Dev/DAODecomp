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
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
}

class DoCancelLoginMessage : public Messages::Message {
public:
    static void* __cdecl Create();
    DoCancelLoginMessage() : Messages::Message() {}
    DoCancelLoginMessage(const DoCancelLoginMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

