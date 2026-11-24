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
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage();
    GoToCodexMessage(const GoToCodexMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    void Read(void* ar);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring text;
};
}
