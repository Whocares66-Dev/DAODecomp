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
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class StoreChangedMessage : public Messages::Message {
public:
    virtual void* GetType();  // override slot 0, matched, 0x00729160
    virtual void* Clone();  // override slot 1, matched, 0x00729190
    virtual void* InitType();  // override slot 2, matched, 0x00729200
    virtual void Read_UInt(void* stream) {}
    virtual void* GetName();  // new slot 6, matched, 0x00729220
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
