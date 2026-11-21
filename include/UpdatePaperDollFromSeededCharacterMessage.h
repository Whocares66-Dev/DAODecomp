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

class UpdatePaperDollFromSeededCharacterMessage : public Messages::Message {
public:
    UpdatePaperDollFromSeededCharacterMessage() : Messages::Message() {
        unk4 = 0;
    }
    UpdatePaperDollFromSeededCharacterMessage(const UpdatePaperDollFromSeededCharacterMessage& other)
        : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    struct GetType {
        static unsigned int s_guard;
    };
    int unk4;
};
