#pragma once
#include "Messages/ClassInfo.h"
#include "VC8StringOperations.h"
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
    virtual void Read(void* stream);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
}
class AddInDetailsMessage : public Messages::Message {
public:
    AddInDetailsMessage();
    AddInDetailsMessage(const AddInDetailsMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();

    std::wstring name;
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    struct GetType { static unsigned int s_guard; };
};


