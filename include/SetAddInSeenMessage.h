#pragma once

struct ClassInfo {
    int unk0;
    ClassInfo* parent;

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
class SetAddInSeenMessage : public Messages::Message {
public:
    struct GetType { static unsigned int s_guard; };
    virtual void * GetType();  // override slot 0, matched, 0x004B27F0
    virtual void * Clone();  // override slot 1, matched, 0x004B3A30
    virtual void * InitType();  // override slot 2, matched, 0x004B2820
    virtual void Read_UInt(void* stream);  // override slot 5, matched, 0x007749C0
    virtual void * GetName();  // new slot 6, matched, 0x004B3AA0
    static ClassInfo s_classInfo;
    SetAddInSeenMessage() : Messages::Message() {
        unk4 = 0;
    }
    SetAddInSeenMessage(const SetAddInSeenMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    static void * Create();
    int unk4;  // +0x4 own, 3 files
};

