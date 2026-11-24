#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace GUI {
class GoToJournalPRCTabMessage : public Messages::Message {
public:
    GoToJournalPRCTabMessage();
    GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage&);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
virtual void Read(void* stream);
    std::wstring name;
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}


