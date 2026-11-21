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
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class ConfirmPurchaseMessage : public Messages::Message {
public:
    ConfirmPurchaseMessage() {}
    ConfirmPurchaseMessage(const ConfirmPurchaseMessage& other) : Messages::Message(other) {}
    virtual void Read_UInt(void* stream) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ConfirmPurchaseMessage * Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

