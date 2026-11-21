#pragma once

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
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

class RefreshBalanceAndEntitlementsMessage : public Messages::Message {
public:
    RefreshBalanceAndEntitlementsMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream) {}
    static void * Create();
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

