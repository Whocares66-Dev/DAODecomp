#pragma once
#include "Messages/ClassInfo.h"
#include "VC8StringOperations.h"
namespace Messages {
class Message {
public:
    Message();
    Message(const Message&);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class GoToJournalPRCTabMessage : public Messages::Message {
public:
    GoToJournalPRCTabMessage();
    GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage&);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
virtual void Read_UInt(void*);
    std::wstring name;
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}


