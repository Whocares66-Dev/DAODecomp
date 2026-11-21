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
};
}

class RotatePaperdollRightMessage : public Messages::Message {
public:
    RotatePaperdollRightMessage() : Messages::Message() { unk4 = 0.0f; }
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    virtual void * GetName();
    static void * Create();
    float unk4;
};
