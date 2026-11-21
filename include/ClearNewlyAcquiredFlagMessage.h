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
    Message();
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
class ClearNewlyAcquiredFlagMessage : public Messages::Message {
public:
    virtual void* GetType();  // override slot 0, matched, 0x00730FC0
    virtual void* Clone();  // override slot 1, matched, 0x00730FF0
    virtual void* InitType();  // override slot 2, matched, 0x00731060
    virtual void Read_UInt(void* stream);  // override slot 5, matched, 0x007749C0
    virtual void* GetName();  // new slot 6, matched, 0x00731080
    ClearNewlyAcquiredFlagMessage() : Messages::Message() {
        field4 = 0;
    }
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    int field4;  // +0x4 own, 3 files
};




