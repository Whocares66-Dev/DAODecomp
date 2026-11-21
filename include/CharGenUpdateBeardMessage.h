#pragma once
#include <new>
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };

class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message { public: static ClassInfo s_classInfo; };
}
class CharGenUpdateBeardMessage : public Messages::GameMessage {
public:
    CharGenUpdateBeardMessage();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf14(void* stream);
    float unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* Create();
};




