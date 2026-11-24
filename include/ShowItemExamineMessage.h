#pragma once
#include "Messages/ClassInfo.h"
#include "VC8StringOperations.h"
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
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
}
class ShowItemExamineMessage : public Messages::Message {
public:
    ShowItemExamineMessage();
    ShowItemExamineMessage(const ShowItemExamineMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~ShowItemExamineMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring name;
    bool flag20;
    bool flag21;
};
