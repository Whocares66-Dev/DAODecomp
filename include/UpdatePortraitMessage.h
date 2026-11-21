#pragma once
#include <new>
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
    static ClassInfo s_classInfo;
    static int s_instanceCount;
};
}
class UpdatePortraitMessage : public Messages::Message {
public:
    UpdatePortraitMessage() {}
    UpdatePortraitMessage(const UpdatePortraitMessage& other) : Messages::Message(other) {}
    static void * Create();
    virtual void Read_UInt(void* stream) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

