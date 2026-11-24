#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace GUI {
class GoToQuestMessage : public Messages::Message {
public:
    GoToQuestMessage();
    GoToQuestMessage(const GoToQuestMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToQuestMessage() {}
    virtual void Read(void* ar);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    typedef struct GetType GetTypeGuard;
    std::wstring text;
    unsigned char flag;
};
}

