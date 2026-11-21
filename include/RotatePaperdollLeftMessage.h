#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    static ClassInfo s_classInfo;
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}
class RotatePaperdollLeftMessage : public Messages::Message {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    RotatePaperdollLeftMessage() : unk4(0) {}
    RotatePaperdollLeftMessage(const RotatePaperdollLeftMessage& other)
        : Messages::Message(other), unk4(other.unk4) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    float unk4;
};
