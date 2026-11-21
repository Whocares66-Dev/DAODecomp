#pragma once

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    static char s_classInfo[0x0];
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class UpdateGameMessage : public Messages::Message {
public:
    UpdateGameMessage() {}
    static void * Create();
    virtual void Read_UInt(void* stream) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

