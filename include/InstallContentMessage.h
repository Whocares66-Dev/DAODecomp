#pragma once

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
    virtual void Read_UInt(void *stream);
    static int s_instanceCount;
};
}

class InstallContentMessage : public Messages::Message {
public:
    InstallContentMessage() { flag4 = 0; }
    __forceinline InstallContentMessage(const InstallContentMessage& other) : Messages::Message(other) { flag4 = other.flag4; }
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    unsigned char flag4;
};
